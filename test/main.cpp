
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

int main(){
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
clapPattern.setStep(1, true);

Pattern snarePattern;

snarePattern.setStep(3, true);
snarePattern.setStep(1, true);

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