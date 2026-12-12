#ifndef AUDIOBUFFER_H
#define AUDIOBUFFER_H

#include <cstdint>
#include <vector>
#include <cstddef>

class AudioBuffer{
    private:
        std::vector <int16_t> samples;
    public:
        AudioBuffer(std::size_t size);
        void setSample(std::size_t index, int16_t value);
};
#endif