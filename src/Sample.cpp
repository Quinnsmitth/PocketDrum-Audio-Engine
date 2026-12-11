#include "Sample.h"
#include <cstdint>
Sample::Sample(std::vector<int16_t> data, int rate, int channels){
    this->audioData = data;
    this->sampleRate = rate;
    this->numChannels = channels;
}

const std::vector<int16_t>& Sample::getAudioData() const {
    return audioData;
}

int Sample::getSampleRate() const{
    return sampleRate;
}

int Sample::getNumChannels() const{
    return numChannels;
}