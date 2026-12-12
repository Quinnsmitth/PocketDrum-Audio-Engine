#include "BufferMixer.h"
#include "Mixer.h"
void BufferMixer::mixBuffers(
        const AudioBuffer& a,
        const AudioBuffer& b,
        AudioBuffer& output
){
    if (a.getSize() != b.getSize() || a.getSize() != output.getSize()){
        throw std::runtime_error("Buffer sizes are different.");
    }

    for(std::size_t i = 0; i < a.getSize(); i++){

        int16_t result = mixer.mix(a.getSample(i), b.getSample(i));
        
        output.setSample(i,result);
    }
}