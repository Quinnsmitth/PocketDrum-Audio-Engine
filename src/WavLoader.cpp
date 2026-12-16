#include "WavLoader.h"
#include <cstdint>
#include <fstream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>
#include <utility>

namespace {
template <typename T>
T readLE(std::ifstream& file) {
    unsigned char bytes[sizeof(T)]{};
    file.read(reinterpret_cast<char*>(bytes), sizeof(bytes));
    if (!file) throw std::runtime_error("Unexpected end of WAV file.");
    uint64_t value = 0;
    for (std::size_t i = 0; i < sizeof(T); ++i)
        value |= static_cast<uint64_t>(bytes[i]) << (8 * i);
    return static_cast<T>(value);
}
void skipBytes(std::ifstream& file, uint64_t count) {
    file.seekg(static_cast<std::streamoff>(count), std::ios::cur);
    if (!file) throw std::runtime_error("Invalid WAV chunk length.");
}
}

Sample WavLoader::load(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file) throw std::runtime_error("Could not open WAV file: " + filename);

    char riff[4], wave[4];
    file.read(riff, 4);
    (void)readLE<uint32_t>(file); // RIFF size
    file.read(wave, 4);
    if (!file || std::string(riff, 4) != "RIFF" || std::string(wave, 4) != "WAVE")
        throw std::runtime_error("Invalid WAV/RIFF header.");

    uint16_t format = 0, channels = 0, bitsPerSample = 0, blockAlign = 0;
    uint32_t sampleRate = 0;
    bool haveFormat = false, haveData = false;
    std::vector<unsigned char> rawData;

    while (file) {
        char id[4];
        file.read(id, 4);
        if (file.gcount() == 0) break;
        if (file.gcount() != 4) throw std::runtime_error("Truncated WAV chunk header.");
        const uint32_t chunkSize = readLE<uint32_t>(file);
        const std::string chunk(id, 4);
        const auto chunkStart = file.tellg();

        if (chunk == "fmt ") {
            if (chunkSize < 16) throw std::runtime_error("WAV fmt chunk is too small.");
            format = readLE<uint16_t>(file);
            channels = readLE<uint16_t>(file);
            sampleRate = readLE<uint32_t>(file);
            (void)readLE<uint32_t>(file); // byte rate
            blockAlign = readLE<uint16_t>(file);
            bitsPerSample = readLE<uint16_t>(file);
            if (format != 1) throw std::runtime_error("Only uncompressed PCM WAV is supported.");
            if (channels != 1 && channels != 2) throw std::runtime_error("WAV must be mono or stereo.");
            if (sampleRate == 0 || bitsPerSample != 16)
                throw std::runtime_error("WAV must contain 16-bit PCM at a valid sample rate.");
            if (blockAlign != channels * sizeof(int16_t))
                throw std::runtime_error("Invalid WAV block alignment.");
            haveFormat = true;
        } else if (chunk == "data") {
            if (chunkSize == 0) throw std::runtime_error("WAV contains no audio data.");
            rawData.resize(chunkSize);
            file.read(reinterpret_cast<char*>(rawData.data()), static_cast<std::streamsize>(chunkSize));
            if (!file) throw std::runtime_error("Truncated WAV audio data.");
            haveData = true;
        }

        if (chunk != "data") {
            file.clear();
            file.seekg(chunkStart + static_cast<std::streamoff>(chunkSize));
            if (!file) throw std::runtime_error("Invalid WAV chunk length.");
        }
        if (chunkSize & 1U) skipBytes(file, 1);
        if (haveFormat && haveData) break;
    }

    if (!haveFormat) throw std::runtime_error("WAV is missing its fmt chunk.");
    if (!haveData) throw std::runtime_error("WAV is missing its data chunk.");
    if (rawData.size() % blockAlign != 0) throw std::runtime_error("WAV data is not frame-aligned.");

    const std::size_t frames = rawData.size() / blockAlign;
    std::vector<int16_t> mono;
    mono.reserve(frames);
    for (std::size_t frame = 0; frame < frames; ++frame) {
        const std::size_t offset = frame * blockAlign;
        const int16_t left = static_cast<int16_t>(
            static_cast<uint16_t>(rawData[offset]) |
            (static_cast<uint16_t>(rawData[offset + 1]) << 8));
        int32_t value = left;
        if (channels == 2) {
            const int16_t right = static_cast<int16_t>(
                static_cast<uint16_t>(rawData[offset + 2]) |
                (static_cast<uint16_t>(rawData[offset + 3]) << 8));
            value = (static_cast<int32_t>(left) + right) / 2;
        }
        mono.push_back(static_cast<int16_t>(value));
    }
    return Sample(std::move(mono), static_cast<int>(sampleRate), 1);
}
