#ifndef PATTERN_H
#define PATTERN_H

#include <string>
#include <vector>

class Pattern{
    private:
        std::vector<bool> steps;    
    public:
        Pattern();
        bool getStep(int index) const;
        void setStep (int index, bool active);
};
#endif