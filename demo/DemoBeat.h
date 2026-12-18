#ifndef DEMOBEAT_H
#define DEMOBEAT_H
// The demo beat, defined once and shared by the live demo and the offline
// WAV renderer. The printed grid is generated from the real Pattern data, so
// it can never disagree with what is actually played.
#include <iostream>
#include <string>
#include <vector>
#include "AudioRenderer.h"
#include "Pattern.h"
#include "Scheduler.h"
#include "Sequencer.h"
#include "VoiceManager.h"
#include "WavLoader.h"

struct DemoTrack {
    const char* name;
    const char* file;
    std::vector<int> steps;
    float volume;
};

inline std::vector<DemoTrack> demoTracks() {
    return {
        {"kick",       "samples/kick.wav",         {0, 8, 10},                    1.0f},
        {"snare",      "samples/snare.wav",        {4, 12},                       0.9f},
        {"clap",       "samples/clap.wav",         {4, 12},                       0.8f},   // layered on the snare
        {"closed hat", "samples/closed_hat.wav",   {0, 2, 4, 6, 8, 10, 12},       0.6f},
        {"open hat",   "samples/open_hat.wav",     {14},                          0.6f},
        {"crash",      "samples/crash_cymbal.wav", {0},                           0.5f},
    };
}

inline void buildDemo(VoiceManager& voices, Sequencer& sequencer, const std::vector<DemoTrack>& tracks) {
    for (const DemoTrack& track : tracks) {
        Voice voice(WavLoader::load(track.file));
        voice.setVolume(track.volume);
        voices.addVoice(std::move(voice));
        Pattern pattern;
        for (int step : track.steps) pattern.setStep(step, true);
        sequencer.addPattern(pattern);
    }
}

inline void printGrid(const std::vector<DemoTrack>& tracks, const Sequencer& sequencer) {
    std::cout << "\n              1 . . . 2 . . . 3 . . . 4 . . .\n";
    for (std::size_t i = 0; i < tracks.size(); ++i) {
        std::string name = tracks[i].name;
        name.resize(12, ' ');
        std::cout << "  " << name << "  ";
        for (int step = 0; step < 16; ++step)
            std::cout << (sequencer.shouldPlay(i, step) ? "X " : ". ");
        std::cout << '\n';
    }
    std::cout << '\n';
}
#endif
