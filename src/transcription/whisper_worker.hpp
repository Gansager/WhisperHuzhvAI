#pragma once

#include <atomic>
#include <functional>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

struct WhisperConfig {
    std::string modelPath;
    int sampleRateHz { 16000 };
    int chunkMs { 3000 };
};

class WhisperWorker {
public:
    using OnTranscript = std::function<void(const std::string& sourceTag, const std::string& text)>;

    explicit WhisperWorker(const WhisperConfig& config);
    ~WhisperWorker();

    void start(OnTranscript callback);
    void stop();

    void push_audio(const std::string& sourceTag, const float* samples, size_t count);

private:
    void thread_loop();

private:
    WhisperConfig config_;
    std::thread thread_;
    std::atomic<bool> running_ { false };
    OnTranscript onTranscript_;

    std::mutex mtx_;
    std::unordered_map<std::string, std::vector<float>> buffersByTag_;
};


