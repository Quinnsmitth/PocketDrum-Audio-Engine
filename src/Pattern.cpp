#include "Pattern.h"
#include "EngineConfig.h"
#include <stdexcept>

Pattern::Pattern() : steps(kStepsPerPattern, false) {}
bool Pattern::getStep(int index) const {
    if (index < 0 || index >= static_cast<int>(steps.size())) throw std::out_of_range("Pattern step must be 0-15.");
    return steps[static_cast<std::size_t>(index)];
}
void Pattern::setStep(int index, bool active) {
    if (index < 0 || index >= static_cast<int>(steps.size())) throw std::out_of_range("Pattern step must be 0-15.");
    steps[static_cast<std::size_t>(index)] = active;
}
