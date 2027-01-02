cmake_minimum_required(VERSION 3.20)
project(ExplosiveEngine LANGUAGES CXX)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(dev-flags INTERFACE)
target_compile_options( dev-flags INTERFACE
                        -Wall -Wextra -Wpedantic -Wconversion -Wno-sign-conversion
                        -fno-omit-frame-pointer
                        $<$<CONFIG:Debug>:-fsanitize=address,undefined>)
target_link_options(dev-flags INTERFACE $<$<CONFIG:Debug>:-fsanitize=address,undefined>)

add_library(engine STATIC engine/oscillator.cpp engine/ramp.cpp engine/wavetable.cpp)
target_include_directories(engine PUBLIC .)
target_compile_features(engine PUBLIC cxx_std_20)
target_link_libraries(engine PRIVATE dev-flags)

add_library(markov-chords STATIC markov-chords/chain.cpp markov-chords/generator.cpp markov-chords/player.cpp)
target_link_libraries(markov-chords PUBLIC engine PRIVATE dev-flags)

add_library(miniaudio STATIC third-party/miniaudio/miniaudio_impl.cpp)
target_include_directories(miniaudio SYSTEM PUBLIC third-party/miniaudio)

add_executable(sine_file apps/sine_file.cpp)
target_link_libraries(sine_file PRIVATE engine miniaudio dev-flags)

add_executable(markov_chords apps/markov_chords.cpp)
target_link_libraries(markov_chords PRIVATE engine markov-chords miniaudio dev-flags)

# Build: cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug