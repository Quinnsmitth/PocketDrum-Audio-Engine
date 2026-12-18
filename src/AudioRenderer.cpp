#include "AudioRenderer.h"
#include <algorithm>
#include <cstddef>

AudioRenderer::AudioRenderer(VoiceManager& manager, Scheduler& audioScheduler, Sequencer& audioSequencer)
    : voiceManager(manager), scheduler(audioScheduler), sequencer(audioSequencer) {}

void AudioRenderer::start() {
    voiceManager.stopAll();
    scheduler.reset();
    triggerCurrentStep();
}
void AudioRenderer::triggerCurrentStep() {
    const std::size_t step = static_cast<std::size_t>(scheduler.getCurrentStep());
    const std::size_t count = sequencer.checkPatternAmount();
    for (std::size_t instrument = 0; instrument < count; ++instrument)
        if (sequencer.shouldPlay(instrument, static_cast<int>(step)))
            voiceManager.triggerVoice(instrument);
}
void AudioRenderer::render(AudioBuffer& buffer) {
    for (std::size_t i = 0; i < buffer.getSize(); ++i) {
        buffer.setSample(i, voiceManager.getNextSample());
        if (scheduler.processFrame()) triggerCurrentStep();
    }
}
void AudioRenderer::render(float* output, std::size_t frameCount, std::size_t channels) {
    if (!output || channels == 0) return;
    for (std::size_t frame = 0; frame < frameCount; ++frame) {
        const float mix = static_cast<float>(voiceManager.getNextMixSample()) / 32768.0f;
        const float sample = masterBus.process(mix);
        for (std::size_t channel = 0; channel < channels; ++channel)
            output[frame * channels + channel] = sample;
        if (scheduler.processFrame()) triggerCurrentStep();
    }
}
