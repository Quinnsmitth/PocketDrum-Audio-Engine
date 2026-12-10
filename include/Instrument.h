#ifndef INSTRUMENT_H
#define INSTRUMENT_H

#include <string>
class Instrument{
    private:
        std::string name;
    public:
        Instrument(std::string instrumentName);
        std::string getName();
};
#endif