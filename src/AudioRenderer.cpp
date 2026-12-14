#include "AudioRenderer.h"
#include <cstddef>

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

    for (std::size_t instrument = 0; instrument < totalInstruments; instrument++){
        if(sequencer.shouldPlay(instrument, static_cast<int>(currentStep))){
            voiceManager.triggerVoice(instrument);
        }
    }
}

void AudioRenderer::render(AudioBuffer& audioBuffer) {
    std::size_t size = audioBuffer.getSize();

    for (std::size_t i = 0; i < size; i++) {
        audioBuffer.setSample(i, voiceManager.getNextSample());

        if (scheduler.processFrame(sequencer)) {
            triggerCurrentStep();
        }
    }
}