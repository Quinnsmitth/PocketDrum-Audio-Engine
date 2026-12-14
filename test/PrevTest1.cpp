
#include <iostream>
#include <cassert>
#include <vector>
#include <cstdint>
#include <stdexcept>

#include "BufferMixer.h"
#include "AudioBuffer.h"
#include "MultiMixer.h"
#include "Mixer.h"
#include "Playback.h"
#include "Sample.h"
#include "Voice.h"
#include "VoiceManager.h"
#include "AudioRenderer.h"
#include "AudioDevice.h"
#include "AudioEngine.h"
#include "Pattern.h"
#include "Sequencer.h"
#include "Scheduler.h"
#include "WavLoader.h"

int main() {

    // =====================================
    // TEST 1: Pattern Creation
    // =====================================

    Pattern kick;
    Pattern snare;

    kick.setStep(0, true);
    kick.setStep(2, true);

    snare.setStep(1, true);
    snare.setStep(3, true);

    assert(kick.getStep(0) == true);
    assert(kick.getStep(1) == false);
    assert(snare.getStep(1) == true);
    assert(snare.getStep(3) == true);

    std::cout << "Test 1 passed: Pattern creation\n";

    // =====================================
    // TEST 2: Sequencer Creation
    // =====================================

    Sequencer sequencer;

    sequencer.addPattern(kick);
    sequencer.addPattern(snare);

    assert(sequencer.checkPatternAmount() == 2);

    std::cout << "Test 2 passed: Sequencer creation\n";

    // =====================================
    // TEST 3: Sequencer Decisions
    // =====================================

    assert(sequencer.shouldPlay(0, 0) == true);
    assert(sequencer.shouldPlay(0, 1) == false);

    assert(sequencer.shouldPlay(1, 1) == true);
    assert(sequencer.shouldPlay(1, 2) == false);

    std::cout << "Test 3 passed: Sequencer decisions\n";

    // =====================================
    // TEST 4: Scheduler Initialization
    // =====================================

    Scheduler scheduler(120, 48000);

    assert(scheduler.getBPM() == 120);
    assert(scheduler.getCurrentStep() == 0);
    assert(scheduler.getFramesPerStep() == 6000.0);

    std::cout << "Test 4 passed: Scheduler initialization\n";

    // =====================================
    // TEST 5: Scheduler Step Advancement
    // =====================================

    scheduler.advanceStep();
    assert(scheduler.getCurrentStep() == 1);

    scheduler.advanceStep();
    assert(scheduler.getCurrentStep() == 2);

    scheduler.advanceStep();
    assert(scheduler.getCurrentStep() == 3);

    std::cout << "Test 5 passed: Step advancement\n";

    // =====================================
    // TEST 6: Scheduler + Sequencer
    // =====================================

    scheduler.reset();

    for (int i = 0; i < 4; i++) {

        std::cout << "\nStep "
                  << scheduler.getCurrentStep() << ":\n";

        scheduler.processStep(sequencer);

        scheduler.advanceStep();
    }

    std::cout << "Test 6 passed: Scheduler + Sequencer\n";

    // =====================================
    // TEST 7: AudioEngine Integration
    // =====================================

    AudioEngine engine;

    Pattern hiHat;

    hiHat.setStep(0, true);
    hiHat.setStep(2, true);

    engine.addPattern(hiHat);

    std::cout << "\nTesting AudioEngine:\n";

    for (int i = 0; i < 4; i++) {

        std::cout << "\nProcessing step " << i << ":\n";

        engine.processCurrentStep();
        engine.advanceStep();
    }

    std::cout << "Test 7 passed: AudioEngine integration\n";

    // =====================================
    // TEST 8: Sample Creation
    // =====================================

    std::vector<int16_t> testData = {
        100, -200, 300, -400
    };

    Sample testSample(testData, 48000, 1);

    assert(testSample.getSampleRate() == 48000);
    assert(testSample.getNumChannels() == 1);
    assert(testSample.getAudioData().size() == 4);
    assert(testSample.getAudioData()[1] == -200);

    std::cout << "Test 8 passed: Sample creation\n";

    // =====================================
    // TEST 9: WAV Loading
    // =====================================

    Sample kickSample =
        WavLoader::load("samples/kick.wav");

    assert(kickSample.getSampleRate() == 48000);
    assert(kickSample.getNumChannels() == 1);
    assert(kickSample.getAudioData().size() == 14400);

    bool containsAudio = false;

    for (int16_t sample : kickSample.getAudioData()) {

        if (sample != 0) {
            containsAudio = true;
            break;
        }
    }

    assert(containsAudio);

    std::cout << "Test 9 passed: WAV loading\n";

    // =====================================
    // TEST 10: Playback
    // =====================================

    std::vector<int16_t> playbackData = {
        100, 200, 300
    };

    Sample playbackSample(playbackData, 48000, 1);

    Playback playback(playbackSample);

    assert(playback.getNextSample() == 100);
    assert(playback.getNextSample() == 200);
    assert(playback.getNextSample() == 300);

    assert(playback.getNextSample() == 0);
    assert(playback.getNextSample() == 0);

    playback.reset();

    assert(playback.getNextSample() == 100);

    std::cout << "Test 10 passed: Playback\n";

    // =====================================
    // TEST 11: Mixer
    // =====================================

    Mixer mixer;

    assert(mixer.mix(10000, 5000) == 15000);
    assert(mixer.mix(-10000, -5000) == -15000);

    assert(mixer.mix(25000, 20000) == 32767);
    assert(mixer.mix(-25000, -20000) == -32768);

    assert(mixer.mix(32767, 0) == 32767);
    assert(mixer.mix(-32768, 0) == -32768);

    assert(mixer.mix(10000, -5000) == 5000);

    std::cout << "Test 11 passed: Mixer\n";

    // =====================================
    // TEST 12: AudioBuffer
    // =====================================

    AudioBuffer buffer(256);

    assert(buffer.getSample(0) == 0);
    assert(buffer.getSample(255) == 0);

    buffer.setSample(0, 1200);
    buffer.setSample(1, -500);

    assert(buffer.getSample(0) == 1200);
    assert(buffer.getSample(1) == -500);

    buffer.clear();

    assert(buffer.getSample(0) == 0);
    assert(buffer.getSample(1) == 0);

    bool exceptionThrown = false;

    try {
        buffer.getSample(256);
    }
    catch (const std::runtime_error&) {
        exceptionThrown = true;
    }

    assert(exceptionThrown);

    std::cout << "Test 12 passed: AudioBuffer\n";

    // =====================================
    // TEST 13: BufferMixer
    // =====================================

    AudioBuffer kick2(4);
    AudioBuffer snare2(4);
    AudioBuffer output(4);

    kick2.setSample(0, 1000);
    kick2.setSample(1, 2000);
    kick2.setSample(2, 3000);
    kick2.setSample(3, 2000);

    snare2.setSample(0, 500);
    snare2.setSample(1, 1000);
    snare2.setSample(2, 500);
    snare2.setSample(3, 2000);

    BufferMixer bufferMixer;

    bufferMixer.mixBuffers(kick2, snare2, output);

    assert(output.getSample(0) == 1500);
    assert(output.getSample(1) == 3000);
    assert(output.getSample(2) == 3500);
    assert(output.getSample(3) == 4000);

    kick2.setSample(0, 25000);
    snare2.setSample(0, 20000);

    bufferMixer.mixBuffers(kick2, snare2, output);

    assert(output.getSample(0) == 32767);

    kick2.setSample(0, -25000);
    snare2.setSample(0, -20000);

    bufferMixer.mixBuffers(kick2, snare2, output);

    assert(output.getSample(0) == -32768);

    AudioBuffer wrongSize(2);

    bool sizeExceptionThrown = false;

    try {
        bufferMixer.mixBuffers(kick2, wrongSize, output);
    }
    catch (const std::runtime_error&) {
        sizeExceptionThrown = true;
    }

    assert(sizeExceptionThrown);

    std::cout << "Test 13 passed: BufferMixer\n";

    // =====================================
    // TEST 14: MultiMixer
    // =====================================

    AudioBuffer kickBuffer(3);
    AudioBuffer snareBuffer(3);
    AudioBuffer hihatBuffer(3);
    AudioBuffer multiOutput(3);

    kickBuffer.setSample(0, 100);
    kickBuffer.setSample(1, 200);
    kickBuffer.setSample(2, 300);

    snareBuffer.setSample(0, 400);
    snareBuffer.setSample(1, 500);
    snareBuffer.setSample(2, 600);

    hihatBuffer.setSample(0, 700);
    hihatBuffer.setSample(1, 800);
    hihatBuffer.setSample(2, 900);

    std::vector<AudioBuffer> instruments = {
        kickBuffer,
        snareBuffer,
        hihatBuffer
    };

    MultiMixer multiMixer;

    multiMixer.mixMultipleBuffers(instruments, multiOutput);

    assert(multiOutput.getSample(0) == 1200);
    assert(multiOutput.getSample(1) == 1500);
    assert(multiOutput.getSample(2) == 1800);

    std::cout << "Test 14 passed: MultiMixer\n";

    // =====================================
    // TEST 15: MultiMixer Clipping
    // =====================================

    AudioBuffer kickClip(3);
    AudioBuffer snareClip(3);
    AudioBuffer hihatClip(3);
    AudioBuffer clipOutput(3);

    kickClip.setSample(0, 25000);
    snareClip.setSample(0, 20000);
    hihatClip.setSample(0, 10000);

    kickClip.setSample(1, -25000);
    snareClip.setSample(1, -20000);
    hihatClip.setSample(1, -10000);

    kickClip.setSample(2, 10000);
    snareClip.setSample(2, -5000);
    hihatClip.setSample(2, 2000);

    std::vector<AudioBuffer> clippingBuffers = {
        kickClip,
        snareClip,
        hihatClip
    };

    multiMixer.mixMultipleBuffers(clippingBuffers, clipOutput);

    assert(clipOutput.getSample(0) == 32767);
    assert(clipOutput.getSample(1) == -32768);
    assert(clipOutput.getSample(2) == 7000);

    std::cout << "Test 15 passed: MultiMixer clipping\n";

    // =====================================
    // TEST 16: Voice Playback
    // =====================================

    std::vector<int16_t> voiceData = {
        100, 200, 300
    };

    Sample voiceSample(voiceData, 48000, 1);

    Voice voice(voiceSample);

    assert(voice.getNextSample() == 0);

    voice.trigger();

    assert(voice.getNextSample() == 100);
    assert(voice.getNextSample() == 200);
    assert(voice.getNextSample() == 300);

    assert(voice.getNextSample() == 0);

    voice.trigger();

    assert(voice.getNextSample() == 100);

    std::cout << "Test 16 passed: Voice playback\n";

    // =====================================
    // TEST 17: VoiceManager Mixing
    // =====================================

    std::vector<int16_t> kickVoiceData = {
        100, 200, 300
    };

    std::vector<int16_t> snareVoiceData = {
        50, 100, 150
    };

    Sample kickVoiceSample(kickVoiceData, 48000, 1);
    Sample snareVoiceSample(snareVoiceData, 48000, 1);

    VoiceManager voiceManager;

    voiceManager.addVoice(Voice(kickVoiceSample));
    voiceManager.addVoice(Voice(snareVoiceSample));

    assert(voiceManager.getNextSample() == 0);

    voiceManager.triggerVoice(0);
    voiceManager.triggerVoice(1);

    assert(voiceManager.getNextSample() == 150);
    assert(voiceManager.getNextSample() == 300);
    assert(voiceManager.getNextSample() == 450);

    assert(voiceManager.getNextSample() == 0);

    std::cout << "Test 17 passed: VoiceManager mixing\n";

    // =====================================
    // TEST 18: VoiceManager Clipping
    // =====================================

    std::vector<int16_t> loudKickData = {
        25000
    };

    std::vector<int16_t> loudSnareData = {
        20000
    };

    Sample loudKickSample(loudKickData, 48000, 1);
    Sample loudSnareSample(loudSnareData, 48000, 1);

    VoiceManager clippingManager;

    clippingManager.addVoice(Voice(loudKickSample));
    clippingManager.addVoice(Voice(loudSnareSample));

    clippingManager.triggerVoice(0);
    clippingManager.triggerVoice(1);

    assert(clippingManager.getNextSample() == 32767);

    std::cout << "Test 18 passed: VoiceManager clipping\n";

    // =====================================
    // TEST 19: VoiceManager Invalid Index
    // =====================================

    bool voiceExceptionThrown = false;

    try {
        voiceManager.triggerVoice(2);
    }
    catch (const std::runtime_error&) {
        voiceExceptionThrown = true;
    }

    assert(voiceExceptionThrown);

    std::cout << "Test 19 passed: VoiceManager bounds checking\n";

    // =====================================
    // TEST 20: AudioRenderer Single Voice
    // =====================================

    std::vector<int16_t> renderData = {
        100, 200, 300, 400
    };

    Sample renderSample(renderData, 48000, 1);

    VoiceManager renderManager;
    renderManager.addVoice(Voice(renderSample));

    Scheduler renderScheduler(120, 48000);
    Sequencer renderSequencer;

    AudioRenderer renderer(
        renderManager,
        renderScheduler,
        renderSequencer
    );

    renderManager.triggerVoice(0);

    AudioBuffer renderBuffer(4);
    renderer.render(renderBuffer);

    assert(renderBuffer.getSample(0) == 100);
    assert(renderBuffer.getSample(1) == 200);
    assert(renderBuffer.getSample(2) == 300);
    assert(renderBuffer.getSample(3) == 400);

    std::cout << "Test 20 passed: AudioRenderer single voice\n";

    // =====================================
    // TEST 21: AudioRenderer Inactive Voice
    // =====================================

    std::vector<int16_t> inactiveData = {
        100, 200, 300, 400
    };

    Sample inactiveSample(inactiveData, 48000, 1);

    VoiceManager inactiveManager;
    inactiveManager.addVoice(Voice(inactiveSample));

    Scheduler inactiveScheduler(120, 48000);
    Sequencer inactiveSequencer;

    AudioRenderer inactiveRenderer(
        inactiveManager,
        inactiveScheduler,
        inactiveSequencer
    );

    AudioBuffer silentBuffer(4);
    inactiveRenderer.render(silentBuffer);

    for (std::size_t i = 0; i < silentBuffer.getSize(); i++) {
        assert(silentBuffer.getSample(i) == 0);
    }

    std::cout << "Test 21 passed: AudioRenderer inactive voice\n";

    // =====================================
    // TEST 22: AudioRenderer Multiple Voices
    // =====================================

    std::vector<int16_t> renderKickData = {
        100, 200, 300, 400
    };

    std::vector<int16_t> renderSnareData = {
        50, 100, 150, 200
    };

    Sample renderKickSample(renderKickData, 48000, 1);
    Sample renderSnareSample(renderSnareData, 48000, 1);

    VoiceManager multipleRenderManager;

    multipleRenderManager.addVoice(Voice(renderKickSample));
    multipleRenderManager.addVoice(Voice(renderSnareSample));

    multipleRenderManager.triggerVoice(0);
    multipleRenderManager.triggerVoice(1);

    Scheduler multipleScheduler(120, 48000);
    Sequencer multipleSequencer;

    AudioRenderer multipleRenderer(
        multipleRenderManager,
        multipleScheduler,
        multipleSequencer
    );

    AudioBuffer multipleBuffer(4);
    multipleRenderer.render(multipleBuffer);

    assert(multipleBuffer.getSample(0) == 150);
    assert(multipleBuffer.getSample(1) == 300);
    assert(multipleBuffer.getSample(2) == 450);
    assert(multipleBuffer.getSample(3) == 600);

    std::cout << "Test 22 passed: AudioRenderer multiple voices\n";

    // =====================================
    // TEST 23: AudioRenderer Clipping
    // =====================================

    std::vector<int16_t> renderLoudKickData = {
        25000, -25000
    };

    std::vector<int16_t> renderLoudSnareData = {
        20000, -20000
    };

    Sample renderLoudKickSample(renderLoudKickData, 48000, 1);
    Sample renderLoudSnareSample(renderLoudSnareData, 48000, 1);

    VoiceManager renderClippingManager;

    renderClippingManager.addVoice(Voice(renderLoudKickSample));
    renderClippingManager.addVoice(Voice(renderLoudSnareSample));

    renderClippingManager.triggerVoice(0);
    renderClippingManager.triggerVoice(1);

    Scheduler clippingScheduler(120, 48000);
    Sequencer clippingSequencer;

    AudioRenderer clippingRenderer(
        renderClippingManager,
        clippingScheduler,
        clippingSequencer
    );

    AudioBuffer clippingBuffer(2);
    clippingRenderer.render(clippingBuffer);

    assert(clippingBuffer.getSample(0) == 32767);
    assert(clippingBuffer.getSample(1) == -32768);

    std::cout << "Test 23 passed: AudioRenderer clipping\n";


    
    
    
// TEST 25: Real WAV Kick and Clap Sequencer Playback

std::cout << "\nTEST 25: Real WAV Kick and Clap Playback\n";

// 1. Load the real WAV samples
Sample realKick = WavLoader::load("samples/kick.wav");
Sample realClap = WavLoader::load("samples/clap.wav");
Sample realSnare = WavLoader::load("samples/snare.wav");

// 2. Create the VoiceManager
VoiceManager realVoiceManager;

realVoiceManager.addVoice(Voice(realKick)); // Voice 0: Kick
realVoiceManager.addVoice(Voice(realClap)); // Voice 1: Clap
realVoiceManager.addVoice(Voice(realSnare)); //Voice 2: snare

// 3. Create the kick pattern
Pattern kickPattern;

kickPattern.setStep(0, true);
kickPattern.setStep(8, true);

// 4. Create the clap pattern
Pattern clapPattern;

clapPattern.setStep(4, true);
clapPattern.setStep(12, true);

Pattern snarePattern;

snarePattern.setStep(3, true);
snarePattern.setStep(13, true);

// 5. Create the sequencer
Sequencer realSequencer;

realSequencer.addPattern(kickPattern);
realSequencer.addPattern(clapPattern);
realSequencer.addPattern(snarePattern);

// 6. Create the scheduler
Scheduler realScheduler(120, 48000);

// 7. Connect the engine components
AudioRenderer realRenderer(
    realVoiceManager,
    realScheduler,
    realSequencer
);

// 8. Create the audio device
AudioDevice realAudioDevice(realRenderer);

// 9. Start playback
if (!realAudioDevice.start()) {
    std::cerr << "Could not start audio device.\n";
    return 1;
}

// 10. Display playback information
std::cout << "\nPlayback started!\n";
std::cout << "BPM: 120\n";
std::cout << "Kick: Steps 0 and 8\n";
std::cout << "Clap: Steps 4 and 12\n";
std::cout << "Pattern: 16 steps\n";
std::cout << "Press ENTER to stop.\n";

// 11. Wait for user input
std::cin.get();

// 12. Stop playback
realAudioDevice.stop();

std::cout << "\nTest 25 finished.\n";
    return 0;
}
