#ifndef SCHEDULER_H
#define SCHEDULER_H
#include "Sequencer.h"

class Scheduler{
    private:
        int bpm;
        int sampleRate;
        int currentStep;
        int framesIntoStep;
    public:
        Scheduler(int bpm, double sampleRate);

        double getFramesPerStep();

        int getBPM();

        int getCurrentStep();
        
        bool processFrame(const Sequencer& sequencer);
        
        void setBPM(int newBpm);

        void setSampleRate(int newSampleRate);
        
        void advanceStep();

        void reset();

        void processStep(const Sequencer& sequencer);

};
#endif