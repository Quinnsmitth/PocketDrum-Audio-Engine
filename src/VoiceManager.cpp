#include "VoiceManager.h"
#include <stdexcept>

int16_t VoiceManager::getNextSample(){
    int32_t totalOfSamples = 0;

    for(size_t voice = 0; voice < voices.size(); voice++){
         totalOfSamples += voices[voice].getNextSample();
    }
    if(totalOfSamples < -32768){
        return -32768;
    }
    if( totalOfSamples > 32767){
        return 32767;
    }
    return static_cast<int16_t>(totalOfSamples);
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