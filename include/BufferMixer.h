#ifndef BUFFERMIXER_H
#define BUFFERMIXER_H

#include "Mixer.h"
#include "AudioBuffer.h"

    class BufferMixer{
        private:
            Mixer mixer;
        public:
            void mixBuffers(
                const AudioBuffer& a,
                const AudioBuffer& b,
                AudioBuffer& output
            );
    };
#endif