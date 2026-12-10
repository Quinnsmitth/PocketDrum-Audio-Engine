#include "Sequencer.h"
#include "Pattern.h"
#include  <stdexcept>
#include <vector>
#include <cstddef>

Sequencer::Sequencer(){};

void Sequencer::addPattern(Pattern pattern){
    patterns.push_back(pattern);
};

bool Sequencer::shouldPlay(std::size_t patternIndex, int step)const {
    if((patternIndex < patterns.size()) && (step <= 15 && step >= 0)){
        return patterns[patternIndex].getStep(step);
    };
    throw std::out_of_range("Invalid pattern index or step");
};

std::size_t Sequencer::checkPatternAmount()const{
    return patterns.size();
}