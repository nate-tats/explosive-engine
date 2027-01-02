#pragma once
#include <cstddef>
#include <span>
#include <vector>
#include <engine/oscillator.h>

namespace ExplosiveEngine {

class Wavetable;

class ChordPlayer {
    public:
        ChordPlayer(const Wavetable* wt, int num_oscs, float sample_rate);
        int get_chord();
        void set_chord(int chord);
        void set_wavetable(const Wavetable* wt);        
        void process(std::span<float> block);

    private:
        float midi_to_freq(int midi);
        void balance_gain();
        void my_voicings();

        std::vector<Oscillator> osc_bank_;
        std::vector<std::vector<int>> voicing_;
        std::size_t num_active_ = 0;
        int chord_ = -1;

};

}