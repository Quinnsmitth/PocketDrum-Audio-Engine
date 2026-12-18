#ifndef VOICEMANAGER_H
#define VOICEMANAGER_H
#include "Voice.h"
#include <cstddef>
#include <cstdint>
#include <vector>

class VoiceManager {
private:
    std::vector<Voice> voices;
public:
    // Sum of all voices, clamped to 16-bit (legacy integer path).
    int16_t getNextSample();
    // Sum of all voices WITHOUT clamping; the master bus shapes it afterwards.
    int32_t getNextMixSample();
    void addVoice(Voice voice);
    void triggerVoice(std::size_t index);
    void stopAll();
    void setVoiceVolume(std::size_t index, float volume);
    std::size_t getVoiceCount() const;
};
#endif
