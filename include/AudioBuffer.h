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
        int16_t getSample(std::size_t index)const;
        std::size_t getSize() const ;
        void setSample(std::size_t index, int16_t value);
        void clear();
        
};
#endif