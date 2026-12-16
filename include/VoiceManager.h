#ifndef VOICEMANAGER_H
#define VOICEMANAGER_H
#include "Voice.h"
#include <cstddef>
#include <vector>

class VoiceManager {
private:
    std::vector<Voice> voices;
public:
    int16_t getNextSample();
    void addVoice(Voice voice);
    void triggerVoice(std::size_t index);
    void stopAll();
    void setVoiceVolume(std::size_t index, float volume);
    std::size_t getVoiceCount() const;
};
#endif
