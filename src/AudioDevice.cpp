
#include "AudioDevice.h"
#include "AudioBuffer.h"
#include <cstddef>

AudioDevice::AudioDevice(AudioRenderer& audioRenderer)
    : renderer(audioRenderer) {
}

AudioDevice::~AudioDevice() {
    if (deviceInitialized) {
        ma_device_uninit(&device);
        deviceInitialized = false;
    }
}

void AudioDevice::audioCallback(
    ma_device* device,
    void* output,
    const void* input,
    ma_uint32 frameCount) {

    (void)input;

    // Recover our AudioDevice object.
    AudioDevice* audioDevice =
        static_cast<AudioDevice*>(device->pUserData);

    // Get the output buffer as floating-point samples.
    float* outputSamples = static_cast<float*>(output);

    // Create a buffer for our engine to render into.
    AudioBuffer audioBuffer(static_cast<std::size_t>(frameCount));

    // Ask our engine to generate audio.
    audioDevice->renderer.render(audioBuffer);

    // Convert 16-bit integer samples into floating-point samples.
    for (ma_uint32 i = 0; i < frameCount; i++) {
        outputSamples[i] =
            static_cast<float>(audioBuffer.getSample(i)) / 32768.0f;
    }
}

bool AudioDevice::start() {

    // Prevent initializing an already initialized device.
    if (deviceInitialized) {
        return false;
    }

    ma_device_config config =
        ma_device_config_init(ma_device_type_playback);

    // Configure audio output.
    config.playback.format = ma_format_f32;
    config.playback.channels = 1;
    config.sampleRate = 48000;

    // Connect our callback.
    config.dataCallback = AudioDevice::audioCallback;

    // Give the callback access to this AudioDevice object.
    config.pUserData = this;
    
    // Initialize the device.
    ma_result result = ma_device_init(NULL, &config, &device);

    if (result != MA_SUCCESS) {
        return false;
    }

    deviceInitialized = true;

    renderer.start();
    
    // Start audio playback.
    result = ma_device_start(&device);

    if (result != MA_SUCCESS) {
        return false;
    }

    return true;
}

void AudioDevice::stop() {
    if (deviceInitialized) {
        ma_device_stop(&device);
    }
}
