#include <iostream>
#include <span>
#include <miniaudio.h>
#include "markov-chords/generator.h"


using namespace ExplosiveEngine;

void data_callback(ma_device* pDevice, void* pOutput, const void* /*pInput*/, ma_uint32 frameCount) {
    ChordGenerator* gen = (ChordGenerator*)pDevice->pUserData;
    std::span<float> block((float*)pOutput, frameCount);
    gen->process(block);
}

int main() {
    float sample_rate = 48000.0f;
    ChordGenerator gen(5, sample_rate);
    bool on = true;

    // setup and start audio output
    ma_device_config config = ma_device_config_init(ma_device_type_playback);
    config.playback.format = ma_format_f32;
    config.playback.channels = 1;
    config.sampleRate = static_cast<int>(sample_rate);
    config.dataCallback = data_callback;
    config.pUserData = &gen;

    ma_device device;
    if (ma_device_init(nullptr, &config, &device) != MA_SUCCESS) {
        std::cerr << "Failed to initialize playback device.\n";
        return 1;
    }

    if (ma_device_start(&device) != MA_SUCCESS) {
        std::cerr << "Failed to start playback device.\n";
        ma_device_uninit(&device);
        return 1;
    }

    std::cout << "Playing. o for on/off, n for next, d for done:\n";
    gen.next();
    std::cout << gen.get_chord_name() << '\n';

    while(1) {
        char c;
        std::cin >> c;
        if (c == 'o') {
            on = !on;
            gen.set_on(on);
        } else if (c == 'n') {
            gen.next();
            std::cout << gen.get_chord_name() << '\n';
        } else if (c == 'd') {
            break;
        }
    }

    ma_device_uninit(&device);      // stops the callback, then cleans up
    return 0;
}