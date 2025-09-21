#pragma once

#include "cli/cli_args.hpp"

#include <chrono>
#include <filesystem>
#include <string>

struct SessionStartInfo {
    std::string startedIso8601;
};

struct SessionEndInfo {
    std::string durationHms;
    std::filesystem::path transcriptPath;
};

class SessionManager {
public:
    explicit SessionManager(const CliArgs& args);

    SessionStartInfo start();
    SessionEndInfo finish();
    void append_transcript(const std::string& sourceTag, const std::string& text) const;

    std::filesystem::path transcript_path() const { return transcriptPath_; }
    std::filesystem::path log_path() const { return logPath_; }

private:
    CliArgs args_;
    std::chrono::steady_clock::time_point startSteady_;
    std::filesystem::path transcriptsDir_;
    std::filesystem::path transcriptPath_;
    std::filesystem::path logPath_;
};


