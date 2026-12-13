#include "VoiceManager.h"
#include <stdexcept>

void VoiceManager::addVoice(Voice voice){
    voices.push_back(voice);
}

void VoiceManager::triggerVoice(std::size_t index){
    if(index >= voices.size()){
        throw std::runtime_error("Index out of bounds");
    }
    voices[index].trigger();
}