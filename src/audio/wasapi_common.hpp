#pragma once

#ifdef _WIN32

#include <Audioclient.h>
#include <Mmdeviceapi.h>
#include <wrl/client.h>

using Microsoft::WRL::ComPtr;

struct ComInit {
    ComInit() { CoInitializeEx(nullptr, COINIT_MULTITHREADED); }
    ~ComInit() { CoUninitialize(); }
};

#endif


