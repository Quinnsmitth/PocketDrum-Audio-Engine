#ifndef VOICEMANAGER_H
#define VOICEMANAGER_H

#include"Voice.h"

#include <vector>
#include<cstddef>

class VoiceManager{
    private:
        std::vector<Voice> voices;
    public:
        int16_t getNextSample();
        void addVoice(Voice voice);
        void triggerVoice(std::size_t index);
};
#endif
