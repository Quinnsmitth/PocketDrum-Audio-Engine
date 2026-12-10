#ifndef AUDIOENGINE_H
#define AUDIOENGINE_H

#include "Sequencer.h"
#include "Scheduler.h"
#include "Pattern.h"
class AudioEngine {
private:
    Sequencer sequencer;
    Scheduler scheduler;

public:
    AudioEngine();

    void addPattern(Pattern pattern);
    void processCurrentStep();
    void advanceStep();
};
#endif