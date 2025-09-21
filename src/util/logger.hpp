#pragma once

#include <chrono>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <string>

class Logger {
public:
    static void init(const std::filesystem::path& logPath);
    static void info(const std::string& message);
    static void error(const std::string& message);

    template <typename... Args>
    static void info(const std::string& fmt, Args&&... args) {
        log("INFO", vformat(fmt, std::forward<Args>(args)...));
    }

    template <typename... Args>
    static void error(const std::string& fmt, Args&&... args) {
        log("ERROR", vformat(fmt, std::forward<Args>(args)...));
    }

private:
    static void log(const char* level, const std::string& message);
    static std::string timestamp_iso8601();
    static std::string vformat(const std::string& fmt);

    template <typename T, typename... Args>
    static std::string vformat(const std::string& fmt, T&& value, Args&&... rest) {
        return vformat(replace_first(fmt, "{}", to_string_any(std::forward<T>(value))), std::forward<Args>(rest)...);
    }

    template <typename T>
    static std::string to_string_any(T&& v) {
        using std::to_string;
        if constexpr (std::is_same_v<std::decay_t<T>, std::string>) {
            return v;
        } else if constexpr (std::is_convertible_v<T, std::string>) {
            return std::string(v);
        } else {
            return to_string(v);
        }
    }

    static std::string replace_first(const std::string& s, const std::string& from, const std::string& to);

private:
    inline static std::mutex s_mutex;
    inline static std::ofstream s_stream;
};


