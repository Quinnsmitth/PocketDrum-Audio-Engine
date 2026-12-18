#ifndef SCHEDULER_H
#define SCHEDULER_H
#include "Sequencer.h"
#include <atomic>

class Scheduler {
private:
    // Atomic so a UI thread can change tempo while the audio thread renders.
    std::atomic<int> bpm;
    std::atomic<int> sampleRate;
    int currentStep;
    double framesIntoStep;
public:
    Scheduler(int bpm, double sampleRate);
    double getFramesPerStep() const;
    int getBPM() const;
    int getCurrentStep() const;
    bool processFrame(const Sequencer& sequencer);
    bool processFrame();
    void setBPM(int newBpm);
    void setSampleRate(int newSampleRate);
    void advanceStep();
    void reset();
    void processStep(const Sequencer& sequencer);
};
#endif
