#include "cli_args.hpp"

#include <iostream>
#include <string>

static bool eq(const std::string& a, const char* b) { return a == b; }

void print_usage() {
    std::cout << "WhisperHuzhvAI\n"
              << "Usage: whisper_huzhvai [options]\n\n"
              << "Options:\n"
              << "  --model <path>           Path to ggml model (default: models/ggml-base.en.bin)\n"
              << "  --mic / --no-mic         Enable/disable microphone capture (default: on)\n"
              << "  --system / --no-system   Enable/disable system audio capture (default: off)\n"
              << "  --chunk-ms <ms>          Chunk size in milliseconds (default: 3000)\n"
              << "  --out <dir>              Transcripts output directory (default: transcripts)\n"
              << "  -h, --help               Show this help\n";
}

bool parse_cli_args(int argc, char** argv, CliArgs& out) {
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (eq(arg, "-h") || eq(arg, "--help")) {
            return false;
        } else if (eq(arg, "--model") && i + 1 < argc) {
            out.modelPath = argv[++i];
        } else if (eq(arg, "--mic")) {
            out.useMic = true;
        } else if (eq(arg, "--no-mic")) {
            out.useMic = false;
        } else if (eq(arg, "--system")) {
            out.useSystem = true;
        } else if (eq(arg, "--no-system")) {
            out.useSystem = false;
        } else if (eq(arg, "--chunk-ms") && i + 1 < argc) {
            out.chunkMs = std::stoi(argv[++i]);
        } else if (eq(arg, "--out") && i + 1 < argc) {
            out.transcriptsDir = argv[++i];
        } else {
            std::cerr << "Unknown option: " << arg << "\n";
            return false;
        }
    }
    return true;
}


