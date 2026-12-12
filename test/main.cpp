#include <iostream>
#include <cassert>
#include <vector>
#include <cstdint>

#include "AudioBuffer.h"
#include"Mixer.h"
#include "Playback.h"
#include "Sample.h"
#include "AudioEngine.h"
#include "Pattern.h"
#include "Sequencer.h"
#include "Scheduler.h"
#include "WavLoader.h"

int main() {

    // =====================================
    // TEST 1: Create and configure Patterns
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
    // TEST 2: Add Patterns to Sequencer
    // =====================================

    Sequencer sequencer;

    sequencer.addPattern(kick);
    sequencer.addPattern(snare);

    assert(sequencer.checkPatternAmount() == 2);

    std::cout << "Test 2 passed: Sequencer creation\n";


    // =====================================
    // TEST 3: Test shouldPlay()
    // =====================================

    assert(sequencer.shouldPlay(0, 0) == true);
    assert(sequencer.shouldPlay(0, 1) == false);

    assert(sequencer.shouldPlay(1, 1) == true);
    assert(sequencer.shouldPlay(1, 2) == false);

    std::cout << "Test 3 passed: Sequencer decisions\n";


    // =====================================
    // TEST 4: Test Scheduler timing
    // =====================================

    Scheduler scheduler(120, 48000);

    assert(scheduler.getBPM() == 120);
    assert(scheduler.getCurrentStep() == 0);

    assert(scheduler.getFramesPerStep() == 6000.0);

    std::cout << "Test 4 passed: Scheduler initialization\n";


    // =====================================
    // TEST 5: Test step advancement
    // =====================================

    scheduler.advanceStep();
    assert(scheduler.getCurrentStep() == 1);

    scheduler.advanceStep();
    assert(scheduler.getCurrentStep() == 2);

    scheduler.advanceStep();
    assert(scheduler.getCurrentStep() == 3);

    std::cout << "Test 5 passed: Step advancement\n";


    // =====================================
    // TEST 6: Test Scheduler + Sequencer
    // =====================================

    scheduler.reset();

    for (int i = 0; i < 4; i++) {

        std::cout << "\nStep " << scheduler.getCurrentStep() << ":\n";

        scheduler.processStep(sequencer);

        scheduler.advanceStep();
    }

    std::cout << "\nAll tests passed!\n";


    // =====================================
    // TEST 7: Test AudioEngine integration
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

    std::cout << "\nTest 7 passed: AudioEngine integration\n";


    // =====================================
    // TEST 8: Test SAMPLE
    // =====================================

    std::vector<int16_t> testData = {100, -200, 300, -400};

    Sample testSample(testData, 48000, 1);

    assert(testSample.getSampleRate() == 48000);
    assert(testSample.getNumChannels() == 1);
    assert(testSample.getAudioData().size() == 4);
    assert(testSample.getAudioData()[1] == -200);

    std::cout << "Test 8 passed: Sample creation\n";


    // =====================================
    // TEST 9: Test WAV Loader
    // =====================================

    Sample kickSample = WavLoader::load("samples/pocketdrum_test_kick.wav");

    assert(kickSample.getSampleRate() == 48000);
    assert(kickSample.getNumChannels() == 1);
    assert(kickSample.getAudioData().size() == 14400);

    std::cout << "Test 9 passed: WAV loading\n";


    std::cout << "\nAll tests passed!\n";

    bool containsAudio = false;
    for (int16_t sample : kickSample.getAudioData()) {
        if (sample != 0) {
            containsAudio = true;
            break;
        }
    }
    // =====================================
    // TEST 10: Test Playback
    // =====================================
    std::vector<int16_t> playbackData = {100, 200, 300};

    Sample playbackSample(playbackData, 48000, 1);

    Playback playback(playbackSample);

    // Test reading samples in order
    assert(playback.getNextSample() == 100);
    assert(playback.getNextSample() == 200);
    assert(playback.getNextSample() == 300);

    // Test that playback returns silence at the end
    assert(playback.getNextSample() == 0);

    // Test that playback stays at the end
    assert(playback.getNextSample() == 0);

    // Test resetting playback
    playback.reset();

    assert(playback.getNextSample() == 100);

    std::cout << "Test 10 passed: Playback\n";
    assert(containsAudio);

    // =====================================
    // TEST 11: Test Playback
    // =====================================  

    Mixer mixer;

    // Normal mixing
    assert(mixer.mix(10000, 5000) == 15000);
    assert(mixer.mix(-10000, -5000) == -15000);

    // Positive clipping
    assert(mixer.mix(25000, 20000) == 32767);

    // Negative clipping
    assert(mixer.mix(-25000, -20000) == -32768);

    // Exact limits
    assert(mixer.mix(32767, 0) == 32767);
    assert(mixer.mix(-32768, 0) == -32768);

    // Mixing positive and negative samples
    assert(mixer.mix(10000, -5000) == 5000);

    std::cout << "Test 11 passed: Mixer\n";

    // =====================================
    // TEST 12: Test Playback
    // ===================================== 
    AudioBuffer buffer(256);

    // Test initial values
    assert(buffer.getSample(0) == 0);
    assert(buffer.getSample(255) == 0);

    // Test setting samples
    buffer.setSample(0, 1200);
    buffer.setSample(1, -500);

    assert(buffer.getSample(0) == 1200);
    assert(buffer.getSample(1) == -500);

    // Test clearing
    buffer.clear();

    assert(buffer.getSample(0) == 0);
    assert(buffer.getSample(1) == 0);

    // Test out-of-bounds access
    bool exceptionThrown = false;

    try {
        buffer.getSample(256);
    } catch (const std::runtime_error&) {
        exceptionThrown = true;
    }

    assert(exceptionThrown);

    std::cout << "Test 12 passed: AudioBuffer\n";
    return 0;
}