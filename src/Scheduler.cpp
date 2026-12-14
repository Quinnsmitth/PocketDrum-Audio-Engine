#include "Pattern.h"
#include "Scheduler.h"
#include "Sequencer.h"
#include <iostream>
Scheduler::Scheduler(int bpm,double sampleRate){
    this->bpm = bpm;
    this->sampleRate = sampleRate;
    this->currentStep = 0;
    this-> framesIntoStep = 0;

}

/*
                    SAMPLERRATE * 60 
 FRAMES PER STEP   = ------------------
                        BPM * 4
*/
double Scheduler::getFramesPerStep(){
    double framesPerStep = (sampleRate * 60) / (bpm * 4 );
    return framesPerStep;
};

int Scheduler::getBPM(){
    return bpm;
};

int Scheduler::getCurrentStep(){
    return currentStep;
};
bool Scheduler::processFrame(const Sequencer& sequencer){
    framesIntoStep++;
    if (framesIntoStep >= getFramesPerStep()){
        framesIntoStep =0;
        advanceStep();
        return true;
    }
    return false;
}
void Scheduler::setBPM(int newBPM){
    bpm = newBPM;
};

void Scheduler::setSampleRate(int newSampleRate){
    sampleRate = newSampleRate;
};

void Scheduler::advanceStep(){
    if(currentStep < 15){
        currentStep++;
    }
    else{
        Scheduler::reset();
    }

};

void Scheduler::reset(){
    currentStep = 0;
    framesIntoStep = 0;
};

void Scheduler::processStep(const Sequencer& sequencer){

    int step = currentStep;
    int patternAmount = sequencer.checkPatternAmount();

    for (int inst = 0; inst < patternAmount; inst++){
        bool shouldPlay = sequencer.shouldPlay(inst,step);
        std::cout << "Pattern " << inst << ": "
          << (shouldPlay ? "PLAY" : "REST") << '\n';    }

};
