// PocketDrum engine tests. No audio device required.
// Run from the project root (needs samples/):  make test
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <new>
#include <string>
#include <thread>
#include <vector>

#if defined(__GNUC__)
#pragma GCC diagnostic ignored "-Wmismatched-new-delete"  // false positive from our counting operator new
#endif

#include "AudioBuffer.h"
#include "AudioEngine.h"
#include "AudioRenderer.h"
#include "EngineConfig.h"
#include "MasterBus.h"
#include "Pattern.h"
#include "Playback.h"
#include "Scheduler.h"
#include "Sequencer.h"
#include "Voice.h"
#include "VoiceManager.h"
#include "WavLoader.h"

int runLegacyTests();

// ---------------------------------------------------------------- allocation counter
// Lets us prove the audio render path never touches the heap.
static std::atomic<bool> g_countAllocs{false};
static std::atomic<long> g_allocCount{0};
void* operator new(std::size_t n) {
    if (g_countAllocs.load(std::memory_order_relaxed)) g_allocCount.fetch_add(1, std::memory_order_relaxed);
    if (void* p = std::malloc(n ? n : 1)) return p;
    throw std::bad_alloc();
}
void operator delete(void* p) noexcept { std::free(p); }
void operator delete(void* p, std::size_t) noexcept { std::free(p); }

// ---------------------------------------------------------------- tiny test harness
static int g_pass = 0, g_fail = 0;
static void check(bool ok, const std::string& what) {
    std::cout << (ok ? "  PASS  " : "  FAIL  ") << what << '\n';
    (ok ? g_pass : g_fail)++;
}
static void section(const char* title) { std::cout << "\n== " << title << " ==\n"; }
template <typename F> static bool throws(F f) { try { f(); } catch (...) { return true; } return false; }

// ---------------------------------------------------------------- helpers
static const std::vector<std::string> kNames = {"kick", "snare", "clap", "closed_hat",
                                                "open_hat", "tom1", "tom2", "crash_cymbal"};
static const int N = static_cast<int>(kNames.size());

static Sample loadNamed(const std::string& n) { return WavLoader::load("samples/" + n + ".wav"); }

struct Rig {
    VoiceManager voices;
    Sequencer sequencer;
    Scheduler scheduler;
    AudioRenderer renderer;
    Rig(unsigned mask, int step, int bpm = 120, float volume = 1.0f)
        : scheduler(bpm, kEngineSampleRate), renderer(voices, scheduler, sequencer) {
        for (int i = 0; i < N; ++i) {
            Voice v(loadNamed(kNames[i]));
            v.setVolume(volume);
            voices.addVoice(v);
            Pattern p;
            if (mask & (1u << i)) p.setStep(step, true);
            sequencer.addPattern(p);
        }
    }
};

// Audible float path (what the device plays), rendered in device-sized chunks.
static std::vector<float> renderFloat(unsigned mask, int step, std::size_t frames, std::size_t chunk = 256) {
    Rig rig(mask, step);
    rig.renderer.start();
    std::vector<float> stereo(frames * 2), mono(frames);
    for (std::size_t pos = 0; pos < frames; pos += chunk)
        rig.renderer.render(stereo.data() + pos * 2, std::min(chunk, frames - pos), 2);
    for (std::size_t i = 0; i < frames; ++i) mono[i] = stereo[i * 2];
    return mono;
}
// Integer path: raw per-voice sums, no master bus. Used as an independent reference.
static std::vector<int16_t> renderInt(unsigned mask, int step, std::size_t frames) {
    Rig rig(mask, step);
    rig.renderer.start();
    AudioBuffer buf(frames);
    rig.renderer.render(buf);
    std::vector<int16_t> out(frames);
    for (std::size_t i = 0; i < frames; ++i) out[i] = buf.getSample(i);
    return out;
}
static std::size_t firstNonZero(const std::vector<float>& v) {
    for (std::size_t i = 0; i < v.size(); ++i) if (v[i] != 0.0f) return i;
    return v.size();
}
static void writeWav(const std::string& path, int channels, int rate, int bits, int format,
                     const std::vector<int16_t>& data, bool extraChunk = false) {
    std::ofstream f(path, std::ios::binary);
    auto p16 = [&](uint16_t v) { f.put(char(v & 255)); f.put(char(v >> 8)); };
    auto p32 = [&](uint32_t v) { p16(v & 0xFFFF); p16(v >> 16); };
    const uint32_t bytes = static_cast<uint32_t>(data.size() * 2);
    f.write("RIFF", 4); p32(36 + bytes + (extraChunk ? 12 : 0)); f.write("WAVE", 4);
    if (extraChunk) { f.write("LIST", 4); p32(3); f.write("abc", 3); f.put(0); } // odd-sized chunk + pad byte
    f.write("fmt ", 4); p32(16); p16(format); p16(channels); p32(rate);
    p32(rate * channels * bits / 8); p16(channels * bits / 8); p16(bits);
    f.write("data", 4); p32(bytes);
    for (int16_t s : data) p16(static_cast<uint16_t>(s));
}

// ---------------------------------------------------------------- tests
static void testSamples() {
    section("Bundled samples");
    for (const auto& n : kNames) {
        Sample s = loadNamed(n);
        bool nonSilent = false;
        for (int16_t v : s.getAudioData()) if (v) { nonSilent = true; break; }
        check(!s.isEmpty() && nonSilent && s.getSampleRate() == kEngineSampleRate,
              n + ".wav loads: " + std::to_string(s.getAudioData().size()) + " frames @ " +
              std::to_string(s.getSampleRate()) + " Hz");
    }
}

static void testSimultaneous() {
    section("Simultaneous instruments on one step");
    const std::size_t F = kEngineSampleRate / 2;
    MasterBus ref;                                   // independent reference for the expected output

    auto expected = [&](const std::vector<std::vector<int16_t>>& solos, std::size_t i) {
        int32_t sum = 0;
        for (const auto& s : solos) sum += s[i];
        return ref.process(static_cast<float>(sum) / 32768.0f);
    };
    auto maxErr = [&](const std::vector<float>& got, const std::vector<std::vector<int16_t>>& solos) {
        double e = 0;
        for (std::size_t i = 0; i < got.size(); ++i) e = std::max(e, double(std::fabs(got[i] - expected(solos, i))));
        return e;
    };

    for (int step : {0, 5, 15}) {
        std::vector<std::vector<int16_t>> solos;
        for (int i = 0; i < N; ++i) solos.push_back(renderInt(1u << i, step, step * 6000 + F));
        auto all = renderFloat((1u << N) - 1, step, step * 6000 + F);
        check(maxErr(all, solos) < 1e-6, "all " + std::to_string(N) + " instruments stacked on step " +
              std::to_string(step) + " == master-bus(sum of solos)");
    }

    // every pair
    int bad = 0, pairs = 0;
    std::vector<std::vector<int16_t>> solos;
    for (int i = 0; i < N; ++i) solos.push_back(renderInt(1u << i, 3, 3 * 6000 + F));
    for (int a = 0; a < N; ++a) for (int b = a + 1; b < N; ++b) {
        ++pairs;
        auto mix = renderFloat((1u << a) | (1u << b), 3, 3 * 6000 + F);
        if (maxErr(mix, {solos[a], solos[b]}) >= 1e-6) ++bad;
    }
    check(bad == 0, "all " + std::to_string(pairs) + " instrument pairs mix correctly");

    // onset: every instrument must start on the same audio frame (offset only by its own leading zeros)
    std::size_t base = 0; bool aligned = true; std::string detail;
    for (int i = 0; i < N; ++i) {
        auto solo = renderFloat(1u << i, 5, 5 * 6000 + F);
        const Sample whole = loadNamed(kNames[i]);
        const auto& d = whole.getAudioData();
        std::size_t lead = 0; while (lead < d.size() && d[lead] == 0) ++lead;
        const std::size_t trigger = firstNonZero(solo) - lead;
        if (i == 0) base = trigger;
        if (trigger != base) aligned = false;
        detail += kNames[i] + "@" + std::to_string(trigger) + " ";
    }
    check(aligned && base == 5 * 6000, "all instruments triggered on the same frame (step 5 = frame 30000): " + detail);

    auto a = renderFloat((1u << N) - 1, 5, 5 * 6000 + F, 256);
    check(a == renderFloat((1u << N) - 1, 5, 5 * 6000 + F, 37) &&
          a == renderFloat((1u << N) - 1, 5, 5 * 6000 + F, 4096),
          "output identical for callback sizes 37 / 256 / 4096");
}

static void testMasterBus() {
    section("Clipping: master bus");
    MasterBus bus;
    bool bounded = true, monotonic = true, odd = true, linearBelowKnee = true, slopeOk = true, finite = true;
    float prev = -2.0f, prevX = 0;
    const float g = bus.getGain();
    for (float x = -8.0f; x <= 8.0f; x += 0.0005f) {
        const float y = bus.process(x);
        if (!std::isfinite(y)) finite = false;
        if (std::fabs(y) > 1.0f) bounded = false;
        if (y + 1e-7f < prev) monotonic = false;
        if (std::fabs(y + bus.process(-x)) > 1e-6f) odd = false;
        if (std::fabs(x * g) <= MasterBus::kKnee && std::fabs(y - x * g) > 1e-7f) linearBelowKnee = false;
        if (x > -8.0f && std::fabs(y - prev) > std::fabs(x - prevX) * g * 1.001f + 1e-6f) slopeOk = false;
        prev = y; prevX = x;
    }
    check(finite && bounded, "output never exceeds +/-1.0 for inputs up to +/-8x full scale");
    check(monotonic, "transfer curve is monotonic (louder in = louder out)");
    check(odd, "transfer curve is symmetric for positive and negative peaks");
    check(linearBelowKnee, "signal below the knee passes through unchanged (just scaled by gain)");
    check(slopeOk, "no jumps or kinks: curve is smooth through the knee");
    bus.setGain(5.0f);  check(bus.getGain() == 2.0f, "gain is clamped to a safe range (upper)");
    bus.setGain(-1.0f); check(bus.getGain() == 0.0f, "gain is clamped to a safe range (lower)");
    bus.setGain(std::nanf("")); check(bus.getGain() == 0.0f, "NaN gain is rejected");

    section("Clipping: real mixes");
    // A lone kick is below the knee, so it must be exactly gain * sample (no coloration).
    auto kick = renderFloat(1u << 0, 0, 14400);
    auto kickRaw = renderInt(1u << 0, 0, 14400);
    double e = 0; for (std::size_t i = 0; i < kick.size(); ++i) e = std::max(e, double(std::fabs(kick[i] - 0.6f * kickRaw[i] / 32768.0f)));
    check(e < 1e-6, "a single kick is untouched by the limiter (error " + std::to_string(e) + ")");

    // Stress beat: every instrument on steps 0/4/8/12 at full volume, 4 bars.
    const std::size_t frames = 6000 * 16 * 4;
    Rig rig(0, 0);
    Sequencer seq; VoiceManager vm;
    for (int i = 0; i < N; ++i) { vm.addVoice(Voice(loadNamed(kNames[i]))); Pattern p; for (int s : {0, 4, 8, 12}) p.setStep(s, true); seq.addPattern(p); }
    Scheduler sch(120, kEngineSampleRate);
    AudioRenderer r(vm, sch, seq);
    r.start();
    std::vector<float> out(frames * 2);
    for (std::size_t pos = 0; pos < frames; pos += 256) r.render(out.data() + pos * 2, std::min<std::size_t>(256, frames - pos), 2);

    // The same beat through the OLD path (raw sum, hard clamp) for comparison.
    VoiceManager vmOld; Sequencer seqOld;
    for (int i = 0; i < N; ++i) { vmOld.addVoice(Voice(loadNamed(kNames[i]))); Pattern p; for (int s : {0, 4, 8, 12}) p.setStep(s, true); seqOld.addPattern(p); }
    Scheduler schOld(120, kEngineSampleRate);
    AudioRenderer rOld(vmOld, schOld, seqOld);
    rOld.start();
    long oldClipped = 0, newClipped = 0, newNearFull = 0, loud = 0; float peak = 0;
    for (std::size_t i = 0; i < frames; ++i) {
        // reproduce the old behaviour: raw integer sum, hard clamp
        const int32_t raw = vmOld.getNextMixSample();
        if (raw > 32767 || raw < -32768) ++oldClipped;
        if (schOld.processFrame()) rOld.triggerCurrentStep();
        const float y = out[i * 2];
        peak = std::max(peak, std::fabs(y));
        if (std::fabs(y) >= 1.0f) ++newClipped;
        if (std::fabs(y) >= 0.999f) ++newNearFull;
        if (std::fabs(raw) > 20000) ++loud;
    }
    std::cout << "        stress beat (8 drums x 4 hits/bar, 4 bars): old hard-clipped samples = " << oldClipped
              << ", new samples at full scale = " << newClipped << ", peak = " << peak << '\n';
    check(oldClipped > 0, "stress beat does clip the old way (test is meaningful)");
    check(newClipped == 0 && peak < 1.0f, "stress beat: zero samples flat-topped at full scale with the master bus");
    check(newNearFull == 0, "stress beat: nothing within 0.1% of full scale");
}

static void testDeclick() {
    section("Retrigger: no click");
    std::vector<int16_t> sine(20000);
    for (std::size_t i = 0; i < sine.size(); ++i) sine[i] = static_cast<int16_t>(20000.0 * std::sin(2.0 * M_PI * 440.0 * double(i) / 48000.0));
    Sample sample(sine, kEngineSampleRate, 1);

    const std::size_t retrigger = 1000;
    Voice v(sample), solo(sample);
    std::vector<int> out;
    v.trigger(); solo.trigger();
    for (std::size_t i = 0; i < retrigger; ++i) out.push_back(v.getNextSample());
    v.trigger();                                        // hit it again while it is still ringing
    for (std::size_t i = 0; i < 3000; ++i) out.push_back(v.getNextSample());

    const int naiveJump = std::abs(int(sine[retrigger]) - int(sine[0]));       // what a hard restart would do
    int worst = 0;
    for (std::size_t i = retrigger - 5; i < retrigger + 300; ++i) worst = std::max(worst, std::abs(out[i] - out[i - 1]));
    std::cout << "        hard restart would jump by " << naiveJump << "; measured largest step = " << worst << '\n';
    check(naiveJump > 10000, "test setup: a hard restart here would produce a big discontinuity");
    check(worst < 3000, "retrigger has no discontinuity (largest sample-to-sample step " + std::to_string(worst) + ")");

    // After the 5 ms fade, output must be exactly a fresh single hit: no pile-up of loudness.
    std::vector<int> fresh;
    for (std::size_t i = 0; i < 3000; ++i) fresh.push_back(solo.getNextSample());
    bool same = true;
    for (std::size_t i = 250; i < 3000; ++i) if (out[retrigger + i] != fresh[i]) same = false;
    check(same, "after the fade the retriggered voice equals a fresh hit (monophonic, no level build-up)");

    // Rapid-fire retriggers every frame must stay bounded and finish cleanly.
    Voice rapid(sample);
    bool ok = true;
    for (int i = 0; i < 5000; ++i) { rapid.trigger(); int s = rapid.getNextSample(); if (s < -32768 || s > 32767) ok = false; }
    check(ok, "retriggering on every single frame stays within range");
    rapid.stop();
    check(!rapid.isActive() && rapid.getNextSample() == 0, "stop() silences a voice (and its fading tail) immediately");

    Voice quiet(sample); quiet.setVolume(0.5f); quiet.trigger();
    Voice loud(sample);  loud.trigger();
    int qs = 0, ls = 0; for (int i = 0; i < 300; ++i) { qs = quiet.getNextSample(); ls = loud.getNextSample(); }
    check(std::abs(qs * 2 - ls) <= 2, "per-voice volume still scales output (0.5 -> half)");
}

static void testRealTimeSafety() {
    section("Real-time safety");
    Sequencer seq; VoiceManager vm;
    for (int i = 0; i < N; ++i) { vm.addVoice(Voice(loadNamed(kNames[i]))); Pattern p; for (int s = 0; s < 16; ++s) p.setStep(s, true); seq.addPattern(p); }
    Scheduler sch(400, kEngineSampleRate);             // fastest tempo, every step re-triggers every voice
    AudioRenderer r(vm, sch, seq);
    r.start();
    std::vector<float> out(512 * 2);
    r.render(out.data(), 512, 2);                      // warm up
    g_allocCount = 0; g_countAllocs = true;
    for (int i = 0; i < 400; ++i) r.render(out.data(), 512, 2);   // ~4 s of audio, thousands of retriggers
    g_countAllocs = false;
    check(g_allocCount.load() == 0, "zero heap allocations while rendering 4 s with constant retriggers (" +
          std::to_string(g_allocCount.load()) + ")");
    bool finite = true; for (float v : out) if (!std::isfinite(v) || std::fabs(v) > 1.0f) finite = false;
    check(finite, "output stays finite and within +/-1");
}

static void testScheduler() {
    section("Scheduler timing");
    {
        Scheduler s(120, kEngineSampleRate);
        check(std::fabs(s.getFramesPerStep() - 6000.0) < 1e-9, "120 BPM = 6000 frames per 16th step");
        std::vector<long> ticks;
        for (long f = 1; f <= 6000L * 20; ++f) if (s.processFrame()) ticks.push_back(f);
        bool exact = ticks.size() == 20;
        for (std::size_t i = 0; i < ticks.size(); ++i) if (ticks[i] != 6000L * long(i + 1)) exact = false;
        check(exact, "steps advance at exactly every 6000th frame");
        check(s.getCurrentStep() == 4, "step counter wraps after 16 (20 ticks -> step 4)");
    }
    {
        Scheduler s(130, kEngineSampleRate);            // non-integer frames per step (5538.46...)
        long ticks = 0;
        for (long f = 0; f < 48000L * 60; ++f) if (s.processFrame()) ++ticks;
        check(ticks == 130 * 4, "130 BPM for 60 s = exactly 520 steps, no drift (got " + std::to_string(ticks) + ")");
    }
    {
        Scheduler s(120, kEngineSampleRate);
        s.setBPM(240);
        check(std::fabs(s.getFramesPerStep() - 3000.0) < 1e-9, "tempo change takes effect (240 BPM = 3000 frames)");
        check(throws([&] { s.setBPM(0); }) && throws([&] { s.setBPM(401); }), "setBPM rejects 0 and 401");
        check(s.getBPM() == 240, "a rejected setBPM leaves the tempo unchanged");
    }
    check(throws([] { Scheduler s(0, 48000); }) && throws([] { Scheduler s(401, 48000); }),
          "constructor rejects BPM outside 1..400 (same range as setBPM)");
    check(throws([] { Scheduler s(120, 0); }) && throws([] { Scheduler s(120, 0.5); }),
          "constructor rejects a sample rate below 1 Hz");
}

static void testRestartAndEngine() {
    section("Restart, sequencer and engine facade");
    Rig rig(0b111, 2);
    std::vector<float> a(48000 * 2), b(48000 * 2);
    rig.renderer.start(); for (std::size_t p = 0; p < 48000; p += 256) rig.renderer.render(a.data() + p * 2, std::min<std::size_t>(256, 48000 - p), 2);
    rig.renderer.start(); for (std::size_t p = 0; p < 48000; p += 256) rig.renderer.render(b.data() + p * 2, std::min<std::size_t>(256, 48000 - p), 2);
    check(a == b, "start() resets cleanly: playing twice gives identical audio");

    Sequencer seq; Pattern p; p.setStep(15, true); seq.addPattern(p);
    check(seq.shouldPlay(0, 15) && !seq.shouldPlay(0, 0), "sequencer reports the right steps");
    check(throws([&] { seq.shouldPlay(0, 16); }) && throws([&] { seq.shouldPlay(0, -1); }) && throws([&] { seq.shouldPlay(1, 0); }),
          "sequencer rejects step 16, step -1 and unknown pattern index");
    check(throws([&] { p.setStep(16, true); }) && throws([&] { p.getStep(-1); }), "pattern rejects out-of-range steps");

    AudioEngine engine;
    check(engine.getBPM() == 120 && engine.getCurrentStep() == 0, "AudioEngine defaults: 120 BPM, step 0");
    for (int i = 0; i < 17; ++i) engine.advanceStep();
    check(engine.getCurrentStep() == 1, "AudioEngine step wraps 16 -> 0");
}

static void testWavLoader() {
    section("WAV loading");
    const std::string dir = "/tmp/pocketdrum_wav_";
    writeWav(dir + "mono.wav", 1, 24000, 16, 1, {100, 200, 300, 400});
    Sample m = WavLoader::load(dir + "mono.wav");
    check(m.getAudioData() == std::vector<int16_t>({100, 200, 300, 400}) && m.getSampleRate() == 24000, "mono 24 kHz WAV loads exactly");

    writeWav(dir + "stereo.wav", 2, 48000, 16, 1, {100, 300, -200, -600});
    Sample st = WavLoader::load(dir + "stereo.wav");
    check(st.getAudioData() == std::vector<int16_t>({200, -400}) && st.getNumChannels() == 1, "stereo is averaged to mono");

    writeWav(dir + "extra.wav", 1, 48000, 16, 1, {7, 8, 9}, true);
    check(WavLoader::load(dir + "extra.wav").getAudioData() == std::vector<int16_t>({7, 8, 9}), "unknown/odd-sized chunks before data are skipped");

    writeWav(dir + "float.wav", 1, 48000, 16, 3, {1, 2});
    writeWav(dir + "eight.wav", 1, 48000, 8, 1, {1, 2});
    { std::ofstream f(dir + "junk.wav", std::ios::binary); f << "this is not a wav file at all"; }
    { std::ofstream f(dir + "empty.wav", std::ios::binary); }
    check(throws([&] { WavLoader::load(dir + "missing.wav"); }), "missing file throws");
    check(throws([&] { WavLoader::load(dir + "junk.wav"); }) && throws([&] { WavLoader::load(dir + "empty.wav"); }), "non-WAV and empty files throw");
    check(throws([&] { WavLoader::load(dir + "float.wav"); }) && throws([&] { WavLoader::load(dir + "eight.wav"); }), "unsupported formats (float, 8-bit) throw");

    Playback half(m, kEngineSampleRate);                 // 24 kHz sample into 48 kHz engine
    int frames = 0; while (!half.isFinished() && frames < 100) { half.getNextSample(); ++frames; }
    check(frames == 8, "24 kHz sample plays at the right speed in the 48 kHz engine (4 samples -> 8 frames)");
}

static void testThreads() {
    section("Live control while rendering (thread safety)");
    Sequencer seq; VoiceManager vm;
    for (int i = 0; i < N; ++i) { vm.addVoice(Voice(loadNamed(kNames[i]))); Pattern p; for (int s = 0; s < 16; s += 2) p.setStep(s, true); seq.addPattern(p); }
    Scheduler sch(120, kEngineSampleRate);
    AudioRenderer r(vm, sch, seq);
    r.start();
    std::atomic<bool> done{false};
    std::thread control([&] {
        int i = 0;
        while (!done.load()) {
            sch.setBPM(60 + (i * 37) % 300);
            r.getMasterBus().setGain(0.2f + float((i * 13) % 100) / 100.0f);
            (void)sch.getBPM(); ++i;
        }
    });
    bool sane = true;
    std::vector<float> out(256 * 2);
    for (int i = 0; i < 1500; ++i) {                    // ~8 s of audio
        r.render(out.data(), 256, 2);
        for (float v : out) if (!std::isfinite(v) || std::fabs(v) > 1.0f) sane = false;
    }
    done = true; control.join();
    check(sane, "tempo and master gain changed from another thread mid-playback: audio stays finite and bounded");
}

int main() {
    std::cout << "== Legacy unit tests (1-23) ==\n";
    runLegacyTests();
    std::cout << "  (all legacy assertions passed)\n";

    testSamples();
    testSimultaneous();
    testMasterBus();
    testDeclick();
    testRealTimeSafety();
    testScheduler();
    testRestartAndEngine();
    testWavLoader();
    testThreads();

    std::cout << "\n==============================\n" << g_pass << " passed, " << g_fail << " failed\n";
    return g_fail ? 1 : 0;
}
