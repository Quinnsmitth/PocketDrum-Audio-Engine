
#include "WavLoader.h"
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <cstdint>
#include <cstddef>
#include <vector>

template <typename T>
T readLittleEndian(std::ifstream& file) {
    char buffer[sizeof(T)];

    file.read(buffer, sizeof(T));

    if (!file) {
        throw std::runtime_error("Could not read binary value.");
    }

    uint64_t result = 0;

    for (std::size_t i = 0; i < sizeof(T); i++) {
        result |= static_cast<uint64_t>(
            static_cast<uint8_t>(buffer[i])
        ) << (8 * i);
    }

    return static_cast<T>(result);
}

Sample WavLoader::load(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);

    if (!file.is_open()) {
        throw std::runtime_error("Could not open WAV file.");
    }

    // Read RIFF identifier
    char buff[4];
    file.read(buff, 4);

    if (!file) {
        throw std::runtime_error("Could not read WAV header.");
    }

    if (std::string(buff, 4) != "RIFF") {
        throw std::runtime_error("Invalid WAV file: missing RIFF header.");
    }

    // Read RIFF chunk size
    char sizeBuffer[4];
    file.read(sizeBuffer, 4);

    if (!file) {
        throw std::runtime_error("Could not read RIFF chunk size.");
    }

    // Read WAVE identifier
    char wavebuff[4];
    file.read(wavebuff, 4);

    if (!file) {
        throw std::runtime_error("Could not read WAVE identifier.");
    }

    if (std::string(wavebuff, 4) != "WAVE") {
        throw std::runtime_error("Invalid WAV file: missing WAVE identifier.");
    }

    uint16_t numChannels = 0;
    uint32_t sampleRate = 0;
    bool foundFormat = false;
    bool foundData = false;
    std::vector<int16_t> audioData;

    while (file) {
        char chunkId[4];
        file.read(chunkId, 4);

        if (!file) {
            break;
        }

        // Read chunk size
        uint32_t chunkSize = readLittleEndian<uint32_t>(file);
        std::string chunkName(chunkId, 4);

        if (chunkName == "fmt ") {
            std::cout << "Found the fmt chunk!\n";

            if (chunkSize < 16) {
                throw std::runtime_error("Invalid fmt chunk size.");
            }

            // Audio format: 1 = PCM
            uint16_t audioFormat = readLittleEndian<uint16_t>(file);

            if (audioFormat != 1) {
                throw std::runtime_error("Unsupported audio format.");
            }

            // Number of channels
            numChannels = readLittleEndian<uint16_t>(file);

            if (numChannels != 1 && numChannels != 2) {
                throw std::runtime_error("Unsupported number of channels.");
            }

            // Sample rate
            sampleRate = readLittleEndian<uint32_t>(file);

            if (sampleRate == 0) {
                throw std::runtime_error("Invalid sample rate.");
            }

            // Byte rate
            uint32_t byteRate = readLittleEndian<uint32_t>(file);

            // Block align
            uint16_t blockAlign = readLittleEndian<uint16_t>(file);

            // Bits per sample
            uint16_t bitsPerSample = readLittleEndian<uint16_t>(file);

            if (bitsPerSample != 16) {
                throw std::runtime_error("Unsupported bit depth.");
            }

            // Validate byte rate
            uint32_t expectedByteRate =
                sampleRate * numChannels * (bitsPerSample / 8);

            if (byteRate != expectedByteRate) {
                throw std::runtime_error("Invalid byte rate.");
            }

            // Validate block alignment
            uint16_t expectedBlockAlign =
                numChannels * (bitsPerSample / 8);

            if (blockAlign != expectedBlockAlign) {
                throw std::runtime_error("Invalid block alignment.");
            }

            std::cout << "Channels: " << numChannels << "\n";
            std::cout << "Sample Rate: " << sampleRate << "\n";
            std::cout << "Byte Rate: " << byteRate << "\n";
            std::cout << "Bits Per Sample: " << bitsPerSample << "\n";
            std::cout << "Format chunk size: " << chunkSize << "\n";

            // Skip any extra fmt bytes and optional padding
            file.seekg(chunkSize - 16 + (chunkSize % 2), std::ios::cur);

            foundFormat = true;
        }
        else if (chunkName == "data") {
            std::cout << "Audio Data Found!\n";

            if (chunkSize == 0) {
                throw std::runtime_error("WAV file contains no audio data.");
            }

            if (chunkSize % sizeof(int16_t) != 0) {
                throw std::runtime_error("Invalid audio data size.");
            }

            std::size_t sampleCount = chunkSize / sizeof(int16_t);
            audioData.resize(sampleCount);

            file.read(
                reinterpret_cast<char*>(audioData.data()),
                chunkSize
            );

            if (!file) {
                throw std::runtime_error("Could not read audio data.");
            }

            foundData = true;
            break;
        }
        else {
            // Skip unknown chunks
            file.seekg(chunkSize + (chunkSize % 2), std::ios::cur);
        }
    }

    if (!foundFormat) {
        throw std::runtime_error("WAV file is missing the fmt chunk.");
    }

    if (!foundData) {
        throw std::runtime_error("WAV file is missing the data chunk.");
    }

    return Sample(audioData, sampleRate, numChannels);
}
