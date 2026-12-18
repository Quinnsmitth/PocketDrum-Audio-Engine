# Changes

## Audio quality
- **Clipping fixed.** The audible path now runs through `MasterBus` (0.6 headroom gain + smooth soft limiter). Previously a full-scale kick plus any other drum hard-clipped. In an 8-drum stress beat, hard-clipped samples went from 21,922 to 0.
- **Retrigger clicks fixed.** `Voice` crossfades a still-ringing hit out over 5 ms when re-triggered, instead of jumping the waveform back to the start.

## Robustness
- `Scheduler` tempo and sample rate are atomic, so tempo can change while playing. `MasterBus` gain is atomic too.
- `Scheduler` constructor now validates BPM with the same 1..400 range as `setBPM`, and rejects sample rates below 1 Hz (a fractional rate used to truncate to 0).
- Sample rate (48000) and steps per pattern (16) are defined once in `EngineConfig.h` instead of being repeated across files.

## Build and tests
- `make test` now exists (the README mentioned it but the Makefile had no such target).
- Makefile tracks header dependencies (editing a header used to leave stale objects), builds into `build/`, links `-lpthread -ldl -lm` on Linux, and adds `render` and `tsan` targets.
- The old `test/main.cpp` (a live-audio demo) moved to `demo/main.cpp`; `test/PrevTest1.cpp` became `test/test_legacy.cpp` (its audio-device test removed, and its Test 19 corrected to match the intentional silent-on-bad-index behavior).
- New `test/test_engine.cpp` with 57 checks (see README).

## Demo
- The demo printed "Clap: Steps 4 and 12" while the code actually used steps 4 and 1. The grid is now generated from the real pattern data and the beat is shared with the new WAV render tool (`tools/render_wav.cpp`).
- The demo catches exceptions (e.g. missing samples) instead of terminating.
