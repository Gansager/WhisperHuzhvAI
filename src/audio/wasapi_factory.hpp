#pragma once

#ifdef _WIN32

#include "audio_source.hpp"
#include <memory>

std::unique_ptr<IAudioSource> create_wasapi_mic();
std::unique_ptr<IAudioSource> create_wasapi_loopback();

#endif


