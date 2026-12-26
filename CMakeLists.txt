cmake_minimum_required(VERSION 3.20)
project(ExplosiveEngine LANGUAGES CXX)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(sine_file apps/sine_file.cpp)
target_compile_options( sine_file PRIVATE
                        -Wall -Wextra -Wpedantic -Wconversion
                        -fsanitize=address,undefined
                        -fno-omit-frame-pointer)

add_library(engine STATIC engine/wavetable.cpp engine/oscillator.cpp)
target_include_directories(engine PUBLIC .)
target_compile_features(engine PUBLIC cxx_std_20)

add_library(miniaudio STATIC third-party/miniaudio/miniaudio_impl.cpp)
target_include_directories(miniaudio SYSTEM PUBLIC third-party/miniaudio)

target_link_options(sine_file PRIVATE -fsanitize=address,undefined)
target_link_libraries(sine_file PRIVATE engine miniaudio)
