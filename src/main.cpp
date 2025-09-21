#include "cli/cli_args.hpp"
#include "util/logger.hpp"
#include "util/color.hpp"
#include "session/session_manager.hpp"
#include "transcription/whisper_worker.hpp"

#ifdef _WIN32
#include "audio/wasapi_factory.hpp"
#endif

#include <atomic>
#include <csignal>
#include <chrono>
#include <iostream>
#include <memory>
#include <thread>

using namespace std::chrono_literals;

namespace { std::atomic<bool> g_shouldExit{false}; void handle_signal(int){ g_shouldExit.store(true);} }

int main(int argc, char** argv) {
    std::signal(SIGINT, handle_signal);
#if defined(SIGTERM)
    std::signal(SIGTERM, handle_signal);
#endif

    CliArgs args;
    if (!parse_cli_args(argc, argv, args)) { print_usage(); return 1; }

    SessionManager session(args);
    const auto startInfo = session.start();
    Logger::info("Session started: {}", startInfo.startedIso8601);
    Logger::info("Model: {}", args.modelPath);

    std::cout << Color::green("[MIC]") << " Ready" << std::endl;
    std::cout << Color::blue("[SYS]") << " Ready" << std::endl;

    WhisperWorker worker(WhisperConfig{ .modelPath = args.modelPath, .sampleRateHz = 16000, .chunkMs = args.chunkMs });
    worker.start([&session](const std::string& tag, const std::string& text){
        if (tag == "MIC") std::cout << Color::green("[MIC]") << " " << text << std::endl;
        else if (tag == "SYS") std::cout << Color::blue("[SYS]") << " " << text << std::endl;
        else std::cout << "[" << tag << "] " << text << std::endl;
        session.append_transcript(tag, text);
    });

#ifdef _WIN32
    std::unique_ptr<IAudioSource> mic;
    std::unique_ptr<IAudioSource> sys;
    if (args.useMic) {
        mic = create_wasapi_mic();
        if (mic) mic->start(AudioFormat{16000,1,16}, [&worker](const float* s, size_t n){ worker.push_audio("MIC", s, n); });
    }
    if (args.useSystem) {
        sys = create_wasapi_loopback();
        if (sys) sys->start(AudioFormat{16000,1,16}, [&worker](const float* s, size_t n){ worker.push_audio("SYS", s, n); });
    }
#endif

    while (!g_shouldExit.load()) std::this_thread::sleep_for(100ms);

#ifdef _WIN32
    if (mic) mic->stop();
    if (sys) sys->stop();
#endif
    worker.stop();

    const auto endInfo = session.finish();
    Logger::info("Duration: {}", endInfo.durationHms);
    Logger::info("Session saved: {}", endInfo.transcriptPath.string());
    return 0;
}


