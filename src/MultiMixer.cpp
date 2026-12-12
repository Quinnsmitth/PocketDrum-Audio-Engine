#include "MultiMixer.h"
#include <cstdint>
#include <stdexcept>

void MultiMixer::mixMultipleBuffers(
    const std::vector<AudioBuffer>& buffers,
    AudioBuffer& output
){
    // Size Check
    for(std::size_t i = 0; i < buffers.size();i++){
        if (buffers[i].getSize() != output.getSize()){
            throw std::runtime_error("Buffers are not the same size as the output.");
        }   
    }

    for (std::size_t i = 0; i < output.getSize(); i++) {

        int32_t mixedSample = 0;

        for (std::size_t j = 0; j < buffers.size(); j++) {

            mixedSample += buffers[j].getSample(i);
        }
        if (mixedSample > 32767) {
            mixedSample = 32767;
        }

        if (mixedSample < -32768) {
            mixedSample = -32768;
        }
        output.setSample(i, static_cast<int16_t>(mixedSample));
    }

}