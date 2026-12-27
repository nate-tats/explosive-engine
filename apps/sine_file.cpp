#include <algorithm>
#include <iostream>
#include <span>
#include <vector>
#include "engine/wavetable.h"
#include "engine/oscillator.h"
#include <miniaudio.h>

int main(int argc, char** argv) {

    // initialize params
    float sample_rate = 48000.0f;
    std::size_t block_size = 64;
    std::size_t table_size = 2049;
    
    float freq = 440.0f;
    if (argc >= 2) {
        freq = std::stof(argv[1]);
    }

    float amplitude = 0.2f;
    float duration = 4.0f;
    std::size_t num_samples = static_cast<std::size_t>(sample_rate * duration);
   
    // setup output stream
    ma_encoder encoder;
    ma_encoder_config config = ma_encoder_config_init(  ma_encoding_format_wav, ma_format_f32,
                                                        1, static_cast<unsigned>(sample_rate));
    
    if (ma_encoder_init_file("out.wav", &config, &encoder) != MA_SUCCESS) { 
        std::cout << "Failed to initialize output file.\n";
        return -1;
    }

    // initialize wt, osc, buffer
    ExplosiveEngine::Wavetable wt(table_size, ExplosiveEngine::Shape::sine);
    ExplosiveEngine::Oscillator osc(&wt, sample_rate);
    osc.set_freq(freq);
    osc.set_amplitude(amplitude);
    std::vector<float> buffer(block_size);

    // process blocks until done
    for(std::size_t i = 0; i < num_samples; i += block_size) {
        std::ranges::fill(buffer, 0);
        std::size_t length = std::min(block_size, num_samples - i);
        std::span<float> block(buffer.data(), length);
        osc.process(block);
        ma_encoder_write_pcm_frames(&encoder, block.data(), length, nullptr);
    }

    ma_encoder_uninit(&encoder);    // close file
    return 0;
}
