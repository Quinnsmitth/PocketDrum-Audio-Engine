#include "AudioEngine.h"

AudioEngine::AudioEngine()
    : scheduler(120,48000){};

void AudioEngine::addPattern(Pattern pattern){
    sequencer.addPattern(pattern);
}

void AudioEngine::processCurrentStep(){
    scheduler.processStep(sequencer);
}

void AudioEngine::advanceStep(){
    scheduler.advanceStep();
}