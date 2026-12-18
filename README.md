# PocketDrum C++ Audio Engine

A sample-based, 16-step drum sequencer engine written in C++17. It uses [miniaudio](https://miniaud.io/) for audio-device output.

## Features

- 16-step patterns and looping playback
- BPM-based scheduling (16th-note steps), drift-free at any tempo
- PCM 16-bit WAV loading (mono and stereo), stereo-to-mono conversion, linear sample-rate conversion to the engine rate
- Any number of instruments can sound on the same step; every instrument triggers on the same audio frame
- Per-instrument volume
- **Master bus**: headroom gain plus a smooth soft limiter, so stacked drums never hard-clip
- **Click-free retriggers**: hitting an instrument again fades the old tail out over 5 ms instead of cutting it
- Real-time audio callback with no heap allocation, locks, or console output (verified by the tests)
- Tempo and master gain can be changed from another thread while playing
- 48 kHz float output through miniaudio

## Requirements

- macOS, Windows, or Linux with a supported audio backend
- Clang or GCC with C++17 support, and `make`

Clang is the default. To use GCC: `make CXX=g++ CC=gcc`.

## Build and run

```sh
make            # build the live demo
./pocketdrum    # run from the project root so samples/ resolves
```

The demo loads the WAV files in `samples/`, prints the beat grid it is playing, and loops until you press ENTER.

| Command        | What it does                                                          |
|----------------|-----------------------------------------------------------------------|
| `make`         | Build the live demo (`./pocketdrum`)                                  |
| `make test`    | Build and run all tests. No audio device needed                       |
| `make render`  | Render the demo beat to `demo_loop.wav` (no audio device needed)      |
| `make tsan`    | Run the tests under ThreadSanitizer                                   |
| `make clean`   | Remove build output                                                   |

Header changes trigger the right rebuilds automatically.

## Tests

`make test` runs the original unit tests (`test/test_legacy.cpp`) plus the engine suite (`test/test_engine.cpp`), which covers:

- simultaneous instruments on one step (all 8 stacked, all 28 pairs, several steps), compared against an independent reference mix
- identical trigger frame for every instrument, and identical output for any audio callback size
- the master bus curve (bounded, monotonic, symmetric, smooth, unchanged below the knee) and real stacked mixes
- click-free retriggers, and level not building up when an instrument is hit repeatedly
- zero heap allocations while rendering with constant retriggers
- scheduler timing (exact step boundaries, no drift, tempo changes, input validation)
- WAV loader edge cases and sample-rate conversion
- changing tempo and gain from another thread during playback

## Engine layout

- `EngineConfig.h`: engine-wide constants (sample rate, steps per pattern)
- `Sample` / `WavLoader`: decoded PCM storage and WAV parsing
- `Playback`: sample cursor with linear interpolation for rate conversion
- `Voice`: one instrument voice (volume, click-free retrigger)
- `VoiceManager`: triggers voices and sums them
- `MasterBus`: headroom gain and soft limiter applied to the final mix
- `Pattern` / `Sequencer`: 16-step pattern data and lookup
- `Scheduler`: 16th-note timing and loop progression
- `AudioRenderer`: advances the scheduler, triggers voices, renders output
- `AudioDevice`: miniaudio playback device and real-time callback
- `AudioBuffer`, `Mixer`, `BufferMixer`, `MultiMixer`: integer buffer utilities

## Output paths

The renderer has two paths:

- `render(float*, frames, channels)` is what the audio device plays. It goes through the master bus (gain 0.6, soft knee at 0.8). A lone drum hit is simply scaled by the gain; only loud pile-ups are compressed. Change the gain with `renderer.getMasterBus().setGain(g)`.
- `render(AudioBuffer&)` is the exact integer path used for deterministic tests. It sums voices and hard-clamps to 16-bit with no master bus.

## Real-time rules

Load samples and add voices/patterns **before** starting the audio device. Do not modify the voice or sequencer collections while playback is running.

Safe to call from another thread during playback: `Scheduler::setBPM()` and `MasterBus::setGain()`.
Not yet safe during playback: editing patterns, adding voices, `setVoiceVolume()`, triggering voices from UI code. Add a command/parameter layer (e.g. a lock-free queue) before connecting UI controls for those.

## Behavior notes

- Each instrument has one voice. Hitting it again while it rings restarts it with a 5 ms crossfade of the old tail. Hits do not stack, so loudness stays consistent.
- There are no choke groups yet (e.g. closed hat cutting open hat).
- `VoiceManager::triggerVoice()` ignores an invalid index (it runs on the audio thread); `setVoiceVolume()` throws `std::out_of_range`.

## Supported WAV format

Uncompressed PCM, 16-bit, mono or stereo. Stereo files are averaged to mono. Samples are resampled during playback to the 48 kHz engine rate.
