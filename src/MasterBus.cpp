#include "MasterBus.h"
#include <algorithm>
#include <cmath>

void MasterBus::setGain(float newGain) {
    if (!std::isfinite(newGain)) return;
    gain.store(std::max(0.0f, std::min(2.0f, newGain)), std::memory_order_relaxed);
}
float MasterBus::getGain() const { return gain.load(std::memory_order_relaxed); }

float MasterBus::process(float input) const {
    const float x = input * gain.load(std::memory_order_relaxed);
    const float magnitude = std::fabs(x);
    if (magnitude <= kKnee) return x;
    // Rational soft knee: slope is exactly 1 at the knee (no kink), then the
    // curve bends over and only approaches full scale asymptotically, so even
    // a huge pile-up never flat-tops at +/-1.0.
    const float room = 1.0f - kKnee;
    const float over = (magnitude - kKnee) / room;
    const float shaped = kKnee + room * (over / (1.0f + over));
    return std::copysign(std::min(shaped, 1.0f), x);
}
