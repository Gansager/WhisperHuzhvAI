#pragma once

#include <vector>

namespace Audio {

class SimpleResampler {
public:
    // Very small linear resampler for mono float streams
    static std::vector<float> resample_linear(const float* in, size_t inCount, int inRate, int outRate) {
        if (inRate == outRate || inCount == 0) {
            return std::vector<float>(in, in + inCount);
        }
        const double ratio = static_cast<double>(outRate) / static_cast<double>(inRate);
        const size_t outCount = static_cast<size_t>(inCount * ratio);
        std::vector<float> out(outCount);
        for (size_t i = 0; i < outCount; ++i) {
            const double srcPos = static_cast<double>(i) / ratio;
            const size_t idx = static_cast<size_t>(srcPos);
            const double frac = srcPos - static_cast<double>(idx);
            const float s0 = in[idx];
            const float s1 = (idx + 1 < inCount) ? in[idx + 1] : s0;
            out[i] = static_cast<float>(s0 + (s1 - s0) * frac);
        }
        return out;
    }
};

}


