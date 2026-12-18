#include "AudioEngine.h"
#include "EngineConfig.h"
#include <utility>
AudioEngine::AudioEngine() : scheduler(120, kEngineSampleRate) {}
void AudioEngine::addPattern(Pattern pattern) { sequencer.addPattern(std::move(pattern)); }
void AudioEngine::processCurrentStep() { scheduler.processStep(sequencer); }
void AudioEngine::advanceStep() { scheduler.advanceStep(); }
void AudioEngine::setBPM(int bpm) { scheduler.setBPM(bpm); }
int AudioEngine::getBPM() const { return scheduler.getBPM(); }
int AudioEngine::getCurrentStep() const { return scheduler.getCurrentStep(); }
Sequencer& AudioEngine::getSequencer() { return sequencer; }
Scheduler& AudioEngine::getScheduler() { return scheduler; }
void AudioEngine::reset() { scheduler.reset(); }
