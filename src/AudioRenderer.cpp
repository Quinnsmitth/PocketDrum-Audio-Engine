#include "AudioRenderer.h"
#include <cstddef>

AudioRenderer::AudioRenderer(VoiceManager& manager)
    :voiceManager(manager){};

void AudioRenderer::render(AudioBuffer& audioBuffer){
    std::size_t size = audioBuffer.getSize();

    for (std::size_t i = 0; i < size; i++ ){
        audioBuffer.setSample(i,voiceManager.getNextSample());
    }
}