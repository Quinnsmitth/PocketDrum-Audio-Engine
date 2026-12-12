#ifndef MULTIMIXER_H
#define MULTIMIXER_H

#include "AudioBuffer.h"
#include <vector>

class MultiMixer {
    public:
        void mixMultipleBuffers(
            const std::vector<AudioBuffer>& buffers,
            AudioBuffer& output
        );
};
#endif