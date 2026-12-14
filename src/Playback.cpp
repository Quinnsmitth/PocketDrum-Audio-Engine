#include "Playback.h"

Playback::Playback(Sample audioSample)
    : sample(audioSample), playbackPosition(0) {

}
int16_t Playback::getNextSample() {

    const std::vector<int16_t>& audioData = sample.getAudioData();

    if (playbackPosition >= audioData.size()) {
        return 0;
    }

    int16_t datapoint = audioData[playbackPosition];

    playbackPosition++;

    return datapoint;
}

bool Playback::isFinished() const {
    return playbackPosition >= sample.getAudioData().size();
}

void Playback::reset() {
    playbackPosition = 0;
}