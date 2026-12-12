#ifndef VOICE_H
#define VOICE_H

#include "Playback.h"

class Voice{
    private:
        Playback playback;
        bool active = false;
    public:
        Voice(Sample audioSample);
        void trigger();
        int16_t getNextSample();

};
#endif