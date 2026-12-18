#include "Scheduler.h"
#include "EngineConfig.h"
#include <iostream>
#include <stdexcept>

Scheduler::Scheduler(int initialBpm, double rate)
    : bpm(initialBpm), sampleRate(static_cast<int>(rate)), currentStep(0), framesIntoStep(0.0) {
    if (static_cast<int>(rate) < 1) throw std::invalid_argument("Sample rate must be at least 1 Hz.");
    if (initialBpm < 1 || initialBpm > 400) throw std::invalid_argument("BPM must be between 1 and 400.");
}
double Scheduler::getFramesPerStep() const {
    return (static_cast<double>(sampleRate.load(std::memory_order_relaxed)) * 60.0) /
           (static_cast<double>(bpm.load(std::memory_order_relaxed)) * 4.0);
}
int Scheduler::getBPM() const { return bpm.load(std::memory_order_relaxed); }
int Scheduler::getCurrentStep() const { return currentStep; }
bool Scheduler::processFrame(const Sequencer&) { return processFrame(); }
bool Scheduler::processFrame() {
    framesIntoStep += 1.0;
    if (framesIntoStep + 1e-9 >= getFramesPerStep()) {
        framesIntoStep -= getFramesPerStep();
        if (framesIntoStep < 0.0) framesIntoStep = 0.0;
        advanceStep();
        return true;
    }
    return false;
}
void Scheduler::setBPM(int value) {
    if (value < 1 || value > 400) throw std::invalid_argument("BPM must be between 1 and 400.");
    bpm.store(value, std::memory_order_relaxed);
}
void Scheduler::setSampleRate(int value) {
    if (value <= 0) throw std::invalid_argument("Sample rate must be positive.");
    sampleRate.store(value, std::memory_order_relaxed);
}
void Scheduler::advanceStep() { currentStep = (currentStep + 1) % kStepsPerPattern; }
void Scheduler::reset() { currentStep = 0; framesIntoStep = 0.0; }
void Scheduler::processStep(const Sequencer& sequencer) {
    for (std::size_t i = 0; i < sequencer.checkPatternAmount(); ++i)
        std::cout << "Pattern " << i << ": " << (sequencer.shouldPlay(i, currentStep) ? "PLAY" : "REST") << '\n';
}
