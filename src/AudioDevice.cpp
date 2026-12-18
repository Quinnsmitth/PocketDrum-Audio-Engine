#include "AudioDevice.h"
#include "EngineConfig.h"

AudioDevice::AudioDevice(AudioRenderer& audioRenderer) : renderer(audioRenderer) {}
AudioDevice::~AudioDevice() {
    if (deviceInitialized) {
        if (deviceStarted) ma_device_stop(&device);
        ma_device_uninit(&device);
        deviceInitialized = false;
        deviceStarted = false;
    }
}
void AudioDevice::audioCallback(ma_device* device, void* output, const void* input, ma_uint32 frameCount) {
    (void)input;
    AudioDevice* self = static_cast<AudioDevice*>(device->pUserData);
    if (!self || !output) return;
    self->renderer.render(static_cast<float*>(output), frameCount,
                          static_cast<std::size_t>(device->playback.channels));
}
bool AudioDevice::start() {
    if (deviceStarted) return false;
    if (!deviceInitialized) {
        ma_device_config config = ma_device_config_init(ma_device_type_playback);
        config.playback.format = ma_format_f32;
        config.playback.channels = 2;
        config.sampleRate = kEngineSampleRate;
        config.periodSizeInFrames = 256;
        config.dataCallback = AudioDevice::audioCallback;
        config.pUserData = this;
        if (ma_device_init(nullptr, &config, &device) != MA_SUCCESS) return false;
        deviceInitialized = true;
    }
    renderer.start();
    if (ma_device_start(&device) != MA_SUCCESS) return false;
    deviceStarted = true;
    return true;
}
void AudioDevice::stop() {
    if (deviceInitialized && deviceStarted) {
        ma_device_stop(&device);
        deviceStarted = false;
    }
}
