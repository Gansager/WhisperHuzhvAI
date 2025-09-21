#ifdef _WIN32

#include "audio_source.hpp"
#include "wasapi_factory.hpp"
#include "wasapi_common.hpp"
#include "../util/logger.hpp"
#include "resampler.hpp"

#include <atomic>
#include <thread>

class WasapiLoopbackSource : public IAudioSource {
public:
    bool start(const AudioFormat& format, AudioCallback onSamples) override {
        format_ = format;
        callback_ = std::move(onSamples);
        running_.store(true);
        thread_ = std::thread(&WasapiLoopbackSource::loop, this);
        return true;
    }

    void stop() override {
        running_.store(false);
        if (thread_.joinable()) thread_.join();
    }

    std::string name() const override { return "SYS"; }

private:
    void loop();

    AudioFormat format_{};
    AudioCallback callback_;
    std::atomic<bool> running_{false};
    std::thread thread_;
};

void WasapiLoopbackSource::loop() {
    ComInit com;

    ComPtr<IMMDeviceEnumerator> enumerator;
    HRESULT hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&enumerator));
    if (FAILED(hr)) { Logger::error("WASAPI: MMDeviceEnumerator failed"); return; }

    ComPtr<IMMDevice> device;
    hr = enumerator->GetDefaultAudioEndpoint(eRender, eConsole, &device);
    if (FAILED(hr)) { Logger::error("WASAPI: GetDefaultAudioEndpoint render failed"); return; }

    ComPtr<IAudioClient> client;
    hr = device->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr, &client);
    if (FAILED(hr)) { Logger::error("WASAPI: Activate IAudioClient render failed"); return; }

    WAVEFORMATEX* mix = nullptr;
    hr = client->GetMixFormat(&mix);
    if (FAILED(hr) || !mix) { Logger::error("WASAPI: GetMixFormat render failed"); return; }

    // Enable loopback flag
    REFERENCE_TIME dur = 10000000; // 1s
    hr = client->Initialize(AUDCLNT_SHAREMODE_SHARED, AUDCLNT_STREAMFLAGS_LOOPBACK | AUDCLNT_STREAMFLAGS_EVENTCALLBACK, dur, 0, mix, nullptr);
    if (FAILED(hr)) { Logger::error("WASAPI: Initialize loopback failed"); return; }

    ComPtr<IAudioCaptureClient> cap;
    hr = client->GetService(IID_PPV_ARGS(&cap));
    if (FAILED(hr)) { Logger::error("WASAPI: GetService IAudioCaptureClient loopback failed"); return; }

    HANDLE ev = CreateEvent(nullptr, FALSE, FALSE, nullptr);
    client->SetEventHandle(ev);
    client->Start();

    const int inRate = static_cast<int>(mix->nSamplesPerSec);

    while (running_.load()) {
        WaitForSingleObject(ev, 50);
        UINT32 frames = 0;
        BYTE* data = nullptr;
        DWORD flags = 0;
        hr = cap->GetBuffer(&data, &frames, &flags, nullptr, nullptr);
        if (SUCCEEDED(hr) && frames > 0 && data) {
            const float* f32 = reinterpret_cast<const float*>(data);
            const size_t count = static_cast<size_t>(frames) * mix->nChannels;
            // Downmix to mono simple average if needed
            std::vector<float> mono;
            mono.reserve(frames);
            if (mix->nChannels == 1) {
                mono.assign(f32, f32 + frames);
            } else {
                for (UINT32 i = 0; i < frames; ++i) {
                    float sum = 0.0f;
                    for (UINT16 c = 0; c < mix->nChannels; ++c) sum += f32[i * mix->nChannels + c];
                    mono.push_back(sum / static_cast<float>(mix->nChannels));
                }
            }

            auto out = Audio::SimpleResampler::resample_linear(mono.data(), mono.size(), inRate, format_.sampleRateHz);
            if (callback_) callback_(out.data(), out.size());

            cap->ReleaseBuffer(frames);
        }
    }

    client->Stop();
}

#endif

#ifdef _WIN32
std::unique_ptr<IAudioSource> create_wasapi_loopback() { return std::unique_ptr<IAudioSource>(new WasapiLoopbackSource()); }
#endif


