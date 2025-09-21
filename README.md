## WhisperHuzhvAI

Windows-first CLI scaffold for streaming transcription with whisper.cpp.

### Quick start (PowerShell)

```powershell
# From repo root
./scripts/setup.ps1 -Model ggml-base.en.bin

# Configure and build this app
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel

# Run
./build/Release/whisper_huzhvai.exe --model models/ggml-base.en.bin --mic --system --chunk-ms 3000
```

Notes:
- `scripts/setup.ps1` clones and builds `external/whisper.cpp` and downloads a model to `models/`.
- Current binary is a scaffold. Next steps add WASAPI mic/system capture and whisper streaming.

### Planned features
- WASAPI microphone and system loopback capture
- Streaming transcription via whisper.cpp
- Colorized real-time CLI: `[MIC]`, `[SYS]`
- Session transcript/text and `.log` in `transcripts/`


