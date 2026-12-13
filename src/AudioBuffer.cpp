
#include "AudioBuffer.h"
#include <stdexcept>

AudioBuffer::AudioBuffer(std::size_t size)
    : samples(size) {
}

int16_t AudioBuffer::getSample(std::size_t index) const {
    if (index >= samples.size()) {
        throw std::runtime_error("Out of bounds");
    }
    return samples[index];
}

std::size_t AudioBuffer::getSize() const {
    return samples.size();
}

void AudioBuffer::setSample(std::size_t index, int16_t value) {
    if (index >= samples.size()) {
        throw std::runtime_error("Out of bounds");
    }
    samples[index] = value;
}

void AudioBuffer::clear() {
    for (std::size_t i = 0; i < samples.size(); i++) {
        samples[i] = 0;
    }
}
