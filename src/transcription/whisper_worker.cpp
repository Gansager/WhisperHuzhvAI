#include "whisper_worker.hpp"
#include "util/logger.hpp"

// whisper.cpp headers (provided when external/whisper.cpp is added)
extern "C" {
    #include "whisper.h"
}

#include <chrono>

using namespace std::chrono_literals;

WhisperWorker::WhisperWorker(const WhisperConfig& config) : config_(config) {}
WhisperWorker::~WhisperWorker() { stop(); }

void WhisperWorker::start(OnTranscript callback) {
    onTranscript_ = std::move(callback);
    running_.store(true);
    thread_ = std::thread(&WhisperWorker::thread_loop, this);
}

void WhisperWorker::stop() {
    if (!running_.exchange(false)) return;
    {
        std::scoped_lock lk(mtx_);
    }
    if (thread_.joinable()) thread_.join();
}

void WhisperWorker::push_audio(const std::string& sourceTag, const float* samples, size_t count) {
    std::scoped_lock lk(mtx_);
    auto& buf = buffersByTag_[sourceTag];
    buf.insert(buf.end(), samples, samples + count);
}

void WhisperWorker::thread_loop() {
    // Initialize whisper context
    struct whisper_context_params cparams = whisper_context_default_params();
    whisper_context* ctx = whisper_init_from_file_with_params(config_.modelPath.c_str(), cparams);
    if (!ctx) {
        Logger::error("Failed to load whisper model: {}", config_.modelPath);
        return;
    }

    const int sample_rate = config_.sampleRateHz;
    const int32_t n_threads = std::max(1u, std::thread::hardware_concurrency());

    while (running_.load()) {
        std::unordered_map<std::string, std::vector<float>> pending;
        {
            std::scoped_lock lk(mtx_);
            pending.swap(buffersByTag_);
        }

        const size_t target_samples = static_cast<size_t>((config_.chunkMs * sample_rate) / 1000);
        if (pending.empty()) { std::this_thread::sleep_for(10ms); continue; }

        for (auto& [tag, buffer] : pending) {
            if (buffer.size() < target_samples) {
                // put back until more arrives
                std::scoped_lock lk(mtx_);
                auto& dst = buffersByTag_[tag];
                dst.insert(dst.end(), buffer.begin(), buffer.end());
                continue;
            }

            whisper_full_params params = whisper_full_default_params(WHISPER_SAMPLING_GREEDY);
            params.print_progress = false;
            params.print_realtime = false;
            params.single_segment = true;
            params.no_context = true;
            params.translate = false;
            params.n_threads = n_threads;

            if (whisper_full(ctx, params, buffer.data(), (int)buffer.size()) == 0) {
                const int n_segments = whisper_full_n_segments(ctx);
                std::string out;
                for (int i = 0; i < n_segments; ++i) {
                    const char* txt = whisper_full_get_segment_text(ctx, i);
                    if (txt) out += txt;
                }
                if (!out.empty() && onTranscript_) onTranscript_(tag, out);
            }
        }
    }

    whisper_free(ctx);
}


