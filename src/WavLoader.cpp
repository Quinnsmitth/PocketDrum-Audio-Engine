#include "WavLoader.h"
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <cstdint>

WavLoader::WavLoader(){}

Sample WavLoader::load(const std::string& filename){
    std::ifstream file(filename, std::ios::binary);

    if(!file.is_open()){
        throw std::runtime_error("Could not open WAV file.");
    }
    
    char buff[4];
    file.read(buff, 4);

    if (!file) {
        throw std::runtime_error("Could not read WAV header.");
    }

    if (std::string(buff, 4) != "RIFF") {
        throw std::runtime_error("Invalid WAV file: missing RIFF header.");
    }

    char sizeBuffer[4];
    file.read(sizeBuffer, 4);

    if (!file) {
        throw std::runtime_error("Could not read RIFF chunk size.");
    }

    char wavebuff[4];
    file.read(wavebuff, 4);

    if (!file) {
    throw std::runtime_error("Could not read WAVE identifier.");
    }

    if(std::string(wavebuff,4) != "WAVE"){
        throw std::runtime_error("Not valid");
    }

    char chunkId[4];
    file.read(chunkId, 4);

    if (!file) {
    throw std::runtime_error("Could not read ChunkID.");
    }

    char chunkSizeBuff[4];
    file.read(chunkSizeBuff, 4);

    if (!file) {
    throw std::runtime_error("Could not read Chunk Size.");
    }

    uint32_t chunkSize =
    static_cast<uint8_t>(chunkSizeBuff[0]) |
    (static_cast<uint32_t>(static_cast<uint8_t>(chunkSizeBuff[1])) << 8) |
    (static_cast<uint32_t>(static_cast<uint8_t>(chunkSizeBuff[2])) << 16) |
    (static_cast<uint32_t>(static_cast<uint8_t>(chunkSizeBuff[3])) << 24);
}