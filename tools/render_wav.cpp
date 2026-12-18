// Renders the demo beat to a 16-bit stereo WAV file with no audio device,
// using the exact same render path as the live engine.
//   ./pocketdrum_render [out.wav] [bars] [bpm]
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include "DemoBeat.h"

static void put16(std::ofstream& f, uint16_t v) { f.put(char(v & 255)); f.put(char(v >> 8)); }
static void put32(std::ofstream& f, uint32_t v) { put16(f, v & 0xFFFF); put16(f, v >> 16); }

int main(int argc, char** argv) {
    const std::string path = argc > 1 ? argv[1] : "demo_loop.wav";
    const int bars = argc > 2 ? std::atoi(argv[2]) : 2;
    const int bpm = argc > 3 ? std::atoi(argv[3]) : 120;
    try {
        const auto tracks = demoTracks();
        VoiceManager voices; Sequencer sequencer;
        buildDemo(voices, sequencer, tracks);
        Scheduler scheduler(bpm, kEngineSampleRate);
        AudioRenderer renderer(voices, scheduler, sequencer);
        renderer.start();

        const std::size_t frames = static_cast<std::size_t>(scheduler.getFramesPerStep() * 16.0 * bars) + kEngineSampleRate; // + 1 s tail
        std::vector<float> out(frames * 2);
        for (std::size_t pos = 0; pos < frames; pos += 256)
            renderer.render(out.data() + pos * 2, std::min<std::size_t>(256, frames - pos), 2);

        std::ofstream f(path, std::ios::binary);
        const uint32_t dataBytes = static_cast<uint32_t>(frames * 4);
        f.write("RIFF", 4); put32(f, 36 + dataBytes); f.write("WAVEfmt ", 8);
        put32(f, 16); put16(f, 1); put16(f, 2); put32(f, kEngineSampleRate);
        put32(f, kEngineSampleRate * 4); put16(f, 4); put16(f, 16);
        f.write("data", 4); put32(f, dataBytes);
        for (float v : out) put16(f, static_cast<uint16_t>(static_cast<int16_t>(std::lrint(std::max(-1.0f, std::min(1.0f, v)) * 32767.0f))));
        std::cout << "Wrote " << path << " (" << bars << " bars @ " << bpm << " BPM)\n";
        return f ? 0 : 1;
    } catch (const std::exception& e) { std::cerr << "Error: " << e.what() << '\n'; return 1; }
}
