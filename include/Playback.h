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
};

#endif