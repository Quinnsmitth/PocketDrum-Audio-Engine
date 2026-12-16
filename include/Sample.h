#ifndef SAMPLE_H
#define SAMPLE_H
#include <vector>
#include <cstdint>

class Sample {
private:
    std::vector<int16_t> audioData;
    int sampleRate;
    int numChannels;
public:
    Sample(std::vector<int16_t> data, int rate, int channels);
    const std::vector<int16_t>& getAudioData() const;
    int getSampleRate() const;
    int getNumChannels() const;
    bool isEmpty() const;
};
#endif
