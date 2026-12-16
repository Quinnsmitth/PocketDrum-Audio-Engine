#ifndef VOICE_H
#define VOICE_H
#include "Playback.h"

class Voice {
private:
    Playback playback;
    bool active = false;
    float volume = 1.0f;
public:
    explicit Voice(Sample audioSample);
    void trigger();
    void stop();
    int16_t getNextSample();
    void setVolume(float newVolume);
    float getVolume() const;
    bool isActive() const;
};
#endif
