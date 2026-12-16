#include "BufferMixer.h"
#include "Mixer.h"
#include <stdexcept>

void BufferMixer::mixBuffers(const AudioBuffer& a, const AudioBuffer& b, AudioBuffer& output) {
    if (a.getSize() != b.getSize() || a.getSize() != output.getSize())
        throw std::runtime_error("Buffer sizes are different.");
    for (std::size_t i = 0; i < a.getSize(); ++i)
        output.setSample(i, mixer.mix(a.getSample(i), b.getSample(i)));
}
