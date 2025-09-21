#include "logger.hpp"

#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>

void Logger::init(const std::filesystem::path& logPath) {
    std::scoped_lock lk(s_mutex);
    if (s_stream.is_open()) return;
    s_stream.open(logPath, std::ios::out | std::ios::trunc);
}

void Logger::info(const std::string& message) { log("INFO", message); }
void Logger::error(const std::string& message) { log("ERROR", message); }

void Logger::log(const char* level, const std::string& message) {
    const std::string ts = timestamp_iso8601();
    std::scoped_lock lk(s_mutex);
    std::cout << "[" << level << "] " << message << std::endl;
    if (s_stream.is_open()) {
        s_stream << "[" << level << "] " << message << "\n";
        s_stream.flush();
    }
}

std::string Logger::timestamp_iso8601() {
    using clock = std::chrono::system_clock;
    const auto now = clock::now();
    const auto t = clock::to_time_t(now);
    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%dT%H:%M:%S");
    return oss.str();
}

std::string Logger::vformat(const std::string& fmt) { return fmt; }

std::string Logger::replace_first(const std::string& s, const std::string& from, const std::string& to) {
    const auto pos = s.find(from);
    if (pos == std::string::npos) return s;
    return s.substr(0, pos) + to + s.substr(pos + from.size());
}


