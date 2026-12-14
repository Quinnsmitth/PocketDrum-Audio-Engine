#ifndef AUDIORENDERER_H
#define AUDIORENDERER_H

#include "AudioBuffer.h"
#include "VoiceManager.h"
#include "Scheduler.h"
#include "Sequencer.h"

class AudioRenderer{
    private:
        VoiceManager& voiceManager;
        Scheduler& scheduler;
        Sequencer& sequencer;

    public:
        AudioRenderer(
            VoiceManager& manager,
            Scheduler& audioScheduler,
            Sequencer& audioSequencer);
        void start();
        void triggerCurrentStep();
        void render(AudioBuffer& audioBuffer);
};
#endif