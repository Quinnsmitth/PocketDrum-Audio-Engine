#include "Sequencer.h"
#include "EngineConfig.h"
#include <stdexcept>
#include <utility>

Sequencer::Sequencer() = default;
void Sequencer::addPattern(Pattern pattern) { patterns.push_back(std::move(pattern)); }
bool Sequencer::shouldPlay(std::size_t patternIndex, int step) const {
    if (patternIndex >= patterns.size()) throw std::out_of_range("Invalid pattern index.");
    if (step < 0 || step >= kStepsPerPattern) throw std::out_of_range("Invalid step index.");
    return patterns[patternIndex].getStep(step);
}
std::size_t Sequencer::checkPatternAmount() const { return patterns.size(); }
