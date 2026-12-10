#include "Pattern.h"
#include <vector>
Pattern::Pattern(){
    this->steps = std::vector <bool>(16,false);
};

bool Pattern::getStep(int index) const{
    return steps[index];
};
void Pattern::setStep(int index, bool active){
    steps[index] = active;
};
