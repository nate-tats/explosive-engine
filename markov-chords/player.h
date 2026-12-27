#pragma once
#include <cstddef>
#include <span>
#include <vector>
#include <engine/oscillator.h>

namespace ExplosiveEngine {

class Wavetable;

class ChordPlayer {
    public:
        ChordPlayer(int num_oscs, const Wavetable* wt, float sample_rate);
        void set_chord(int chord);
        void set_gain(float gain_factor);
        void set_wavetable(const Wavetable* wt);
        void process(std::span<float> block);

    private:
        float midi_to_freq(int midi);
        void my_voicings();

        std::vector<Oscillator> osc_bank_;
        std::size_t num_active_ = 0;
        float gain_ = 1;
        std::vector<std::vector<int>> voicing_;

};

}