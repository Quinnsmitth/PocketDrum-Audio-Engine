#ifndef AUDIODEVICE_H
#define AUDIODEVICE_H
#include "AudioRenderer.h"
#include "miniaudio.h"

class AudioDevice {
private:
    ma_device device{};
    AudioRenderer& renderer;
    bool deviceInitialized = false;
    bool deviceStarted = false;
    static void audioCallback(ma_device* device, void* output, const void* input, ma_uint32 frameCount);
public:
    explicit AudioDevice(AudioRenderer& audioRenderer);
    ~AudioDevice();
    bool start();
    void stop();
};
#endif
