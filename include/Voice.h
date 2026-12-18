#ifndef VOICE_H
#define VOICE_H
#include "Playback.h"

// One instrument voice. Re-triggering a voice that is still sounding does not
// cut it off abruptly (which produces a click); the old tail is faded out over
// a few milliseconds while the new hit starts. The voice stays monophonic per
// instrument, so repeated hits never pile up in loudness.
class Voice {
private:
    static constexpr int kDeclickFrames = 240; // 5 ms at 48 kHz

    Playback playback;   // the hit that is currently playing
    Playback releasing;  // the previous hit, fading out after a retrigger
    bool active = false;
    bool releasingActive = false;
    float releaseGain = 0.0f;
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
