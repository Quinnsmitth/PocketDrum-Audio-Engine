#include "Voice.h"
#include "EngineConfig.h"
#include <algorithm>
#include <cmath>
#include <utility>

Voice::Voice(Sample audioSample)
    : playback(audioSample, kEngineSampleRate),
      releasing(std::move(audioSample), kEngineSampleRate) {}

void Voice::trigger() {
    if (active) {
        // Hand the still-sounding hit to the fade-out slot. std::swap only
        // moves buffers around, so nothing is allocated on the audio thread.
        std::swap(playback, releasing);
        releasingActive = true;
        releaseGain = 1.0f;
    }
    playback.reset();
    active = !playback.isFinished();
}
void Voice::stop() {
    active = false;
    releasingActive = false;
    releaseGain = 0.0f;
    playback.reset();
    releasing.reset();
}
int16_t Voice::getNextSample() {
    if (!active && !releasingActive) return 0;
    float sum = 0.0f;
    if (active) {
        sum += static_cast<float>(playback.getNextSample());
        if (playback.isFinished()) active = false;
    }
    if (releasingActive) {
        sum += static_cast<float>(releasing.getNextSample()) * releaseGain;
        releaseGain -= 1.0f / static_cast<float>(kDeclickFrames);
        if (releaseGain <= 0.0f || releasing.isFinished()) releasingActive = false;
    }
    const float scaled = sum * volume;
    const float bounded = std::max(-32768.0f, std::min(32767.0f, scaled));
    return static_cast<int16_t>(std::lrint(bounded));
}
void Voice::setVolume(float newVolume) {
    volume = std::max(0.0f, std::min(1.0f, newVolume));
}
float Voice::getVolume() const { return volume; }
bool Voice::isActive() const { return active || releasingActive; }
