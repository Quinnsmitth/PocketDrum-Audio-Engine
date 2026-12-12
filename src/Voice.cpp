#include "Voice.h"

Voice::Voice(Sample audioSample)
    : playback(audioSample){
}

void Voice::trigger(){
    playback.reset();
    active = true;
}

int16_t Voice::getNextSample() {
      if (!active) {
        return 0;
    }

    int16_t nextSample = playback.getNextSample();

    if(playback.isFinished()){
        active = false;
    }
    return nextSample;
}