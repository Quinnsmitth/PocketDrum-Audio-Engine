#include "AudioDevice.h"
#include "AudioBuffer.h"
#include <cstddef>
AudioDevice::AudioDevice(AudioRenderer& audioRenderer)
    : renderer(audioRenderer) {
}

AudioDevice::~AudioDevice() {
    if(deviceInitialized){
        ma_device_uninit(&device);
    }
}
void AudioDevice::audioCallback(
    ma_device* device,
    void* output,
    const void* input,
    ma_uint32 frameCount){
        //Retrives pointer we stored earlier and converts that pointer into a audioDevice pointer allowing us to access the renderer through audioDevice
        AudioDevice* audioDevice = static_cast<AudioDevice*>(device->pUserData);

        //Miniaudio expects us to write floating-point samples into the output memory. conversion below.
        float* outputSamples  = static_cast<float*>(output);

        AudioBuffer audioBuffer(static_cast<std::size_t>(frameCount));        
        audioDevice ->renderer.render(audioBuffer);





}
bool AudioDevice::start(){
    
    ma_device_config config = ma_device_config_init(ma_device_type_playback);

    //configure audio output

    config.playback.format = ma_format_f32;
    config.playback.channels = 1;
    config.sampleRate = 48000;

    //connectign our callback
    config.dataCallback = AudioDevice::audioCallback;

    // Give the callback access to the AudioDevice obj
    config.pUserData = this;

    //init the device

    ma_result result = ma_device_init(NULL, &config, &device);

    if(result != MA_SUCCESS){
        return false;
    }

    deviceInitialized = true;
    result = ma_device_start(&device);

    if(result != MA_SUCCESS){
        return false;
    }

    return true;

}