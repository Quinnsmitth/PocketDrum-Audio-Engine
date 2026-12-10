#ifndef SEQUENCER_H
#define SEQUENCER_H
#include <vector>
#include"Pattern.h"

class Sequencer{
    private:
        std::vector <Pattern> patterns;
    public:
        Sequencer();

        std::size_t checkPatternAmount() const;

        bool shouldPlay( std::size_t patternIndex, int step) const;

        void addPattern(Pattern pattern);
};
#endif