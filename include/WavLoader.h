#ifndef WAVLOADER_H
#define WAVLOADER_H

#include<string>
#include "Sample.h"

class WavLoader{
    public:
        static Sample load(const std::string& filename);

};
#endif