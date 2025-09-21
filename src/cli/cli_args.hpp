#pragma once

#include <string>

struct CliArgs {
    std::string modelPath { "models/ggml-base.en.bin" };
    std::string transcriptsDir { "transcripts" };
    bool useMic { true };
    bool useSystem { false };
    int chunkMs { 3000 };
};

bool parse_cli_args(int argc, char** argv, CliArgs& out);
void print_usage();


