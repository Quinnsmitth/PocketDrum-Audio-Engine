#include "Mixer.h"
//Hard clipping fix to a  better clipping technique later.
int16_t Mixer::mix(int16_t a, int16_t b){
    int result = a + b;

    if (result > 32767){
        return 32767;
    }

    if (result < -32768){
        return -32768;
    }

    return static_cast<int16_t>(result);
} 