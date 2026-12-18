#ifndef MASTERBUS_H
#define MASTERBUS_H
#include <atomic>

// Master output stage: fixed headroom gain followed by a smooth soft limiter.
//
// Stacking drums on one step (kick + snare + clap + hat ...) can sum far past
// full scale. Hard clipping flattens the waveform peaks and sounds harsh, so
// the bus first applies a headroom gain and then rolls peaks off with a smooth
// curve that starts at `kKnee`. Below the knee the signal passes through
// unchanged (a lone drum hit is just scaled by the gain); above it the curve
// is continuous, monotonic, and stays strictly below +/-1.0.
class MasterBus {
public:
    static constexpr float kKnee = 0.8f;
    static constexpr float kDefaultGain = 0.6f;

    // Safe to call from a UI thread while the audio thread is rendering.
    void setGain(float newGain);
    float getGain() const;

    // Real-time safe: no allocation, no locks.
    float process(float input) const;

private:
    std::atomic<float> gain{kDefaultGain};
};
#endif
