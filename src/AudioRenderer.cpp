#include "AudioRenderer.h"
#include <cstddef>
#include <iostream>
AudioRenderer::AudioRenderer(
    VoiceManager& manager,
    Scheduler& audioScheduler,
    Sequencer& audioSequencer
)
    : voiceManager(manager),
      scheduler(audioScheduler),
      sequencer(audioSequencer) {
}

void AudioRenderer::start(){
    scheduler.reset();
    triggerCurrentStep();
}

void AudioRenderer::triggerCurrentStep(){

    std::size_t currentStep = scheduler.getCurrentStep();
    std::size_t totalInstruments = sequencer.checkPatternAmount();

    std::cout << "Step: " << currentStep << "\n";

    for (std::size_t instrument = 0; instrument < totalInstruments; instrument++){

        if(sequencer.shouldPlay(instrument, static_cast<int>(currentStep))){

            std::cout << "Triggering instrument: " << instrument << "\n";

            voiceManager.triggerVoice(instrument);
        }
    }
}

void AudioRenderer::render(AudioBuffer& audioBuffer) {
    std::size_t size = audioBuffer.getSize();

    int32_t peak = 0;

    for (std::size_t i = 0; i < size; i++) {
        int16_t sample = voiceManager.getNextSample();

        audioBuffer.setSample(i, sample);

        int32_t magnitude = std::abs(static_cast<int32_t>(sample));

        if (magnitude > peak) {
            peak = magnitude;
        }

        if (scheduler.processFrame(sequencer)) {
            triggerCurrentStep();
        }
    }

    std::cout << "Rendered buffer peak: " << peak << "\n";
}