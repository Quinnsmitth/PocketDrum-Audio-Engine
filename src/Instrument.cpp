#include "Instrument.h"

Instrument::Instrument(std::string instrumentName){
    this->name = instrumentName;
}

std::string Instrument::getName(){
    return name;
}