#include "VoiceManager.h"
#include <algorithm>
#include <cstdint>
#include <stdexcept>

int32_t VoiceManager::getNextMixSample() {
    int32_t sum = 0;
    for (Voice& voice : voices) sum += voice.getNextSample();
    return sum;
}
int16_t VoiceManager::getNextSample() {
    const int32_t sum = std::max<int32_t>(-32768, std::min<int32_t>(32767, getNextMixSample()));
    return static_cast<int16_t>(sum);
}
void VoiceManager::addVoice(Voice voice) { voices.push_back(voice); }
void VoiceManager::triggerVoice(std::size_t index) {
    if (index >= voices.size()) return; // Safe on the real-time audio thread.
    voices[index].trigger();
}

void VoiceManager::setVoiceVolume(std::size_t index, float volume) {
    if (index >= voices.size()) throw std::out_of_range("Voice index out of range.");
    voices[index].setVolume(volume);
}
std::size_t VoiceManager::getVoiceCount() const { return voices.size(); }

void VoiceManager::stopAll() {
    for (Voice& voice : voices) voice.stop();
}
