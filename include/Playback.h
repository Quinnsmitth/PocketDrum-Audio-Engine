#ifndef PLAYBACK_H
#define PLAYBACK_H
#include "Sample.h"
#include "EngineConfig.h"
#include <cstddef>
#include <cstdint>

class Playback {
private:
    Sample sample;
    double playbackPosition;
    int outputSampleRate;
public:
    explicit Playback(Sample audioSample, int targetSampleRate = kEngineSampleRate);
    int16_t getNextSample();
    bool isFinished() const;
    void reset();
};
#endif
