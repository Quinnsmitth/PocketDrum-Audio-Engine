// PocketDrum live demo: plays a looping 16-step beat until you press ENTER.
// Run from the project root so the relative samples/ paths resolve.
#include <iostream>
#include <stdexcept>
#include "AudioDevice.h"
#include "DemoBeat.h"

int main() {
    try {
        const std::vector<DemoTrack> tracks = demoTracks();

        VoiceManager voices;
        Sequencer sequencer;
        buildDemo(voices, sequencer, tracks);   // load everything BEFORE the audio device starts

        Scheduler scheduler(120, kEngineSampleRate);
        AudioRenderer renderer(voices, scheduler, sequencer);
        AudioDevice device(renderer);

        if (!device.start()) {
            std::cerr << "Could not start audio device.\n";
            return 1;
        }

        std::cout << "PocketDrum playing at " << scheduler.getBPM() << " BPM (16 steps, looping)";
        printGrid(tracks, sequencer);
        std::cout << "Step 0 and 4/12 stack several drums on one step.\nPress ENTER to stop.\n";
        std::cin.get();
        device.stop();
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
