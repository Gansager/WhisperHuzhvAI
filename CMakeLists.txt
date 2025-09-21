cmake_minimum_required(VERSION 3.20)

project(WhisperHuzhvAI VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
  add_compile_options(/W4 /permissive-)
else()
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_executable(whisper_huzhvai
  src/main.cpp
  src/cli/cli_args.cpp
  src/util/logger.cpp
  src/session/session_manager.cpp
  src/transcription/whisper_worker.cpp
  src/audio/wasapi_common.hpp
  src/audio/wasapi_mic.cpp
  src/audio/wasapi_loopback.cpp
  src/audio/resampler.hpp
  src/audio/audio_source.hpp
  src/audio/wasapi_factory.hpp
)

target_include_directories(whisper_huzhvai PRIVATE src)

if(WIN32)
  target_compile_definitions(whisper_huzhvai PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
  target_link_libraries(whisper_huzhvai PRIVATE shlwapi avrt ole32)
endif()

install(TARGETS whisper_huzhvai RUNTIME DESTINATION bin)

# Optional: if external/whisper.cpp exists, expose include/lib dirs for future integration
set(WHISPER_CPP_ROOT ${CMAKE_SOURCE_DIR}/external/whisper.cpp)
if(EXISTS ${WHISPER_CPP_ROOT}/CMakeLists.txt)
  message(STATUS "Found whisper.cpp at ${WHISPER_CPP_ROOT}")
  add_subdirectory(${WHISPER_CPP_ROOT} external_whispercpp)
  target_include_directories(whisper_huzhvai PRIVATE ${WHISPER_CPP_ROOT} ${WHISPER_CPP_ROOT}/include)
  target_link_libraries(whisper_huzhvai PRIVATE whisper)
endif()


