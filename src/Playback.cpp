#include "Playback.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

Playback::Playback(Sample audioSample, int targetSampleRate)
    : sample(std::move(audioSample)), playbackPosition(0.0), outputSampleRate(targetSampleRate) {
    if (outputSampleRate <= 0 || sample.getSampleRate() <= 0)
        throw std::invalid_argument("Sample rates must be positive.");
}
int16_t Playback::getNextSample() {
    const auto& data = sample.getAudioData();
    if (playbackPosition >= static_cast<double>(data.size()) || data.empty()) return 0;
    const std::size_t index = static_cast<std::size_t>(playbackPosition);
    const std::size_t next = std::min(index + 1, data.size() - 1);
    const double fraction = playbackPosition - static_cast<double>(index);
    const double value = static_cast<double>(data[index]) * (1.0 - fraction) +
                         static_cast<double>(data[next]) * fraction;
    playbackPosition += static_cast<double>(sample.getSampleRate()) /
                        static_cast<double>(outputSampleRate);
    const double clipped = std::max(-32768.0, std::min(32767.0, value));
    return static_cast<int16_t>(std::lrint(clipped));
}
bool Playback::isFinished() const {
    return playbackPosition >= static_cast<double>(sample.getAudioData().size());
}
void Playback::reset() { playbackPosition = 0.0; }
