#include "AudioBuffer.h"

AudioBuffer::AudioBuffer(std::size_t size)
    : samples(size){
    
}
void AudioBuffer::setSample(std::size_t index, int16_t value){
    if( index >= samples.size()){
        throw std::runtime_error("our of bounds");
    }
    samples[index] = value;
}