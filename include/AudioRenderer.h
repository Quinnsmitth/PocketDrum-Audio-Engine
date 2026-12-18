#ifndef AUDIORENDERER_H

#define AUDIORENDERER_H
#include "AudioBuffer.h"
#include "VoiceManager.h"
#include "Scheduler.h"
#include "Sequencer.h"
#include "MasterBus.h"
#include <cstddef>

class AudioRenderer {
private:
    VoiceManager& voiceManager;
    Scheduler& scheduler;
    Sequencer& sequencer;
    MasterBus masterBus;
public:
    AudioRenderer(VoiceManager& manager, Scheduler& audioScheduler, Sequencer& audioSequencer);
    void start();
    void triggerCurrentStep();
    void render(AudioBuffer& audioBuffer);
    // Audible path (used by the audio device): mix -> master bus -> float output.
    void render(float* output, std::size_t frameCount, std::size_t channels);
    MasterBus& getMasterBus() { return masterBus; }
};
#endif
