#include <iostream>
#include <span>
#include <vector>
#include "engine/wavetable.h"
#include "engine/oscillator.h"
#include "markov-chords/chain.h"
#include "markov-chords/player.h"
#include <miniaudio.h>

int main() {

    // initialize params
    float sample_rate = 48000.0f;
    std::size_t block_size = 64;
    std::size_t table_size = 2049;
    float duration = 20.0f;
    float chord_duration = 1.0f;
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
    ExplosiveEngine::MarkovChain chain;
    ExplosiveEngine::ChordPlayer player(5, &wt, sample_rate);
    player.set_chord(chain.step());
    player.set_gain(0.1f);
    std::vector<float> buffer(block_size);

    // process blocks until done
    std::size_t i = 0, j = 0;
    while (i < num_samples) {
        if (j >= static_cast<std::size_t>(sample_rate * chord_duration)) {
            player.set_chord(chain.step());
            j -= static_cast<std::size_t>(sample_rate * chord_duration);
        }
        std::ranges::fill(buffer, 0);
        std::size_t length = std::min(block_size, num_samples - i);
        std::span<float> block(buffer.data(), length);
        player.process(block);
        ma_encoder_write_pcm_frames(&encoder, block.data(), length, nullptr);
        i += block_size, j += block_size;
    }

    ma_encoder_uninit(&encoder);    // close file
    return 0;
}
