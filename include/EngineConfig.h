#ifndef ENGINECONFIG_H
#define ENGINECONFIG_H

// Single source of truth for engine-wide constants.
constexpr int kEngineSampleRate = 48000;  // output rate used by device, scheduler and sample playback
constexpr int kStepsPerPattern  = 16;     // 16th-note steps per pattern

#endif
