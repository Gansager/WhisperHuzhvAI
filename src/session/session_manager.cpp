#include "session_manager.hpp"
#include "util/logger.hpp"

#include <ctime>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>

using namespace std::chrono;

namespace {
    std::string now_iso8601() {
        const auto now = system_clock::now();
        const auto t = system_clock::to_time_t(now);
        std::tm tm{};
#ifdef _WIN32
        localtime_s(&tm, &t);
#else
        localtime_r(&t, &tm);
#endif
        std::ostringstream oss;
        oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
        return oss.str();
    }

    std::string stamp_for_filename() {
        const auto now = system_clock::now();
        const auto t = system_clock::to_time_t(now);
        std::tm tm{};
#ifdef _WIN32
        localtime_s(&tm, &t);
#else
        localtime_r(&t, &tm);
#endif
        std::ostringstream oss;
        oss << std::put_time(&tm, "%Y%m%d_%H%M%S");
        return oss.str();
    }
}

SessionManager::SessionManager(const CliArgs& args) : args_(args) {}

SessionStartInfo SessionManager::start() {
    transcriptsDir_ = args_.transcriptsDir;
    std::filesystem::create_directories(transcriptsDir_);

    const auto stamp = stamp_for_filename();
    transcriptPath_ = transcriptsDir_ / ("session_" + stamp + ".txt");
    logPath_ = transcriptsDir_ / ("session_" + stamp + ".log");

    Logger::init(logPath_);
    Logger::info("Session started: {}", now_iso8601());

    // Create empty transcript file
    std::ofstream(transcriptPath_, std::ios::out | std::ios::trunc).close();

    startSteady_ = steady_clock::now();
    return SessionStartInfo{ .startedIso8601 = now_iso8601() };
}

SessionEndInfo SessionManager::finish() {
    const auto end = steady_clock::now();
    const auto dur = duration_cast<seconds>(end - startSteady_).count();
    const int h = static_cast<int>(dur / 3600);
    const int m = static_cast<int>((dur % 3600) / 60);
    const int s = static_cast<int>(dur % 60);
    char buf[16];
    std::snprintf(buf, sizeof(buf), "%02d:%02d:%02d", h, m, s);

    return SessionEndInfo{ .durationHms = buf, .transcriptPath = transcriptPath_ };
}

void SessionManager::append_transcript(const std::string& sourceTag, const std::string& text) const {
    std::ofstream ofs(transcriptPath_, std::ios::out | std::ios::app);
    ofs << "[" << sourceTag << "] " << text << "\n";
}


