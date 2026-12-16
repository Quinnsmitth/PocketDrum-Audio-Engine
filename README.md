# PocketDrum C++ Audio Engine

A sample-based, 16-step drum sequencer engine written in C++17. It uses [miniaudio](https://miniaud.io/) for audio-device output.

## Features

- 16-step patterns and looping playback
- BPM-based scheduling (16th-note steps)
- PCM 16-bit WAV sample loading (mono and stereo)
- Stereo-to-mono conversion and linear sample-rate conversion to the device rate
- Multiple simultaneous instrument voices
- Per-instrument volume
- Multi-voice mixing with output saturation
- Real-time audio callback that renders directly into the device output buffer (no per-callback `AudioBuffer` allocation or console logging)
- 48 kHz float output through miniaudio

## Requirements

- macOS, Windows, or Linux with a supported audio backend
- Clang or GCC with C++17 support
- `make`

The project currently uses Clang by default. To use GCC, set `CXX=g++ CC=gcc` when invoking make.

## Build and run

From the project root:

```sh
make clean
make
./pocketdrum
```

The demo loads the eight WAV files in `samples/`, starts a programmed 16-step beat, and waits for ENTER to stop playback. Run it from the project root so the relative `samples/` paths resolve.

## Run unit tests

```sh
make test
```

The unit tests cover WAV loading, pattern bounds, sequencer lookup, scheduler timing and looping, sample-rate conversion, simultaneous voices, volume settings, and renderer output. They do not require an audio device.

## Engine layout

- `Sample` / `WavLoader`: decoded PCM sample storage and WAV parsing
- `Playback`: sample cursor and linear interpolation for sample-rate conversion
- `Voice`: one playable instrument voice with volume
- `VoiceManager`: triggers and mixes instrument voices
- `Pattern` / `Sequencer`: 16-step pattern data and instrument-to-pattern lookup
- `Scheduler`: 16th-note timing and loop progression
- `AudioRenderer`: advances the scheduler and renders voices
- `AudioDevice`: miniaudio playback device and real-time callback
- `AudioBuffer`, `Mixer`, `BufferMixer`, `MultiMixer`: utility buffer and mixing classes

## Important real-time rule

Load samples and add voices/patterns before starting the audio device. Do not modify the voice or sequencer collections while playback is running. The current engine is designed for a fixed instrument layout during playback; safe live pattern editing and cross-thread control messaging should be added as a dedicated command/parameter layer before connecting UI controls.

## Supported WAV format

The loader supports uncompressed PCM, 16-bit, mono or stereo WAV. Stereo files are converted to mono. Samples are resampled during playback to the engine's configured output rate (currently 48 kHz).
