#include "Sample.h"
#include <utility>
Sample::Sample(std::vector<int16_t> data, int rate, int channels)
    : audioData(std::move(data)), sampleRate(rate), numChannels(channels) {}
const std::vector<int16_t>& Sample::getAudioData() const { return audioData; }
int Sample::getSampleRate() const { return sampleRate; }
int Sample::getNumChannels() const { return numChannels; }
bool Sample::isEmpty() const { return audioData.empty(); }
