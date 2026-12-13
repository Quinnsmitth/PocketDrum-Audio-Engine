#ifndef AUDIORENDERER_H
#define AUDIORENDERER_H

#include "AudioBuffer.h"
#include "VoiceManager.h"

class AudioRenderer{
    private:
        VoiceManager& voiceManager;

    public:
        AudioRenderer(VoiceManager& manager);
        void render(AudioBuffer& audioBuffer);
};
#endif