#include "VoiceManager.h"
#include <stdexcept>

int16_t VoiceManager::getNextSample() {
    int32_t totalOfSamples = 0;

    for (std::size_t voice = 0; voice < voices.size(); voice++) {
        totalOfSamples += voices[voice].getNextSample();
    }

    // Reduce the combined volume to prevent clipping.
    return static_cast<int16_t>(totalOfSamples / 2);
}

void VoiceManager::addVoice(Voice voice){
    voices.push_back(voice);
}

void VoiceManager::triggerVoice(std::size_t index){
    if(index >= voices.size()){
        throw std::runtime_error("Index out of bounds");
    }
    voices[index].trigger();
}