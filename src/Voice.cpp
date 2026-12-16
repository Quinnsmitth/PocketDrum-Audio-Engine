#include "Voice.h"
#include <algorithm>
#include <cmath>
#include <utility>

Voice::Voice(Sample audioSample) : playback(std::move(audioSample)) {}
void Voice::trigger() {
    playback.reset();
    active = !playback.isFinished();
}
void Voice::stop() {
    active = false;
    playback.reset();
}
int16_t Voice::getNextSample() {
    if (!active) return 0;
    const int16_t raw = playback.getNextSample();
    if (playback.isFinished()) active = false;
    const float scaled = static_cast<float>(raw) * volume;
    const float bounded = std::max(-32768.0f, std::min(32767.0f, scaled));
    return static_cast<int16_t>(std::lrint(bounded));
}
void Voice::setVolume(float newVolume) {
    volume = std::max(0.0f, std::min(1.0f, newVolume));
}
float Voice::getVolume() const { return volume; }
bool Voice::isActive() const { return active; }
