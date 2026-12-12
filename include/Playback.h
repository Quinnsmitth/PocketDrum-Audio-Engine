#ifndef PLAYBACK_H
#define PLAYBACK_H
#include "Sample.h"
#include <cstddef>

class Playback {
private:
    Sample sample;
    std::size_t playbackPosition;

public:
    Playback(Sample audioSample);
    //Potential change incase of 24 or 32 bit depth
    int16_t getNextSample();
    bool isFinished() const;
    void reset();
};

#endif