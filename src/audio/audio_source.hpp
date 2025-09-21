#pragma once

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

struct AudioFormat {
    int sampleRateHz { 16000 };
    int numChannels { 1 };
    int bitsPerSample { 16 };
};

using AudioCallback = std::function<void(const float* samples, size_t count)>;

class IAudioSource {
public:
    virtual ~IAudioSource() = default;
    virtual bool start(const AudioFormat& format, AudioCallback onSamples) = 0;
    virtual void stop() = 0;
    virtual std::string name() const = 0;
};


