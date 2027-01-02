#pragma once
#include <atomic>
#include <span>
#include <string>
#include <vector>
#include "engine/ramp.h"
#include "engine/wavetable.h"
#include "markov-chords/chain.h"
#include "markov-chords/player.h"

namespace ExplosiveEngine {

class ChordGenerator {
    public:
        ChordGenerator(int num_oscs, float sample_rate)
                : player_(&wt_, num_oscs, sample_rate), gain_ramp_(sample_rate) {}

        std::string get_chord_name();
        void next();
        void set_gain(float gain);
        void set_on(bool on);
        void process(std::span<float> block);

    private:
        Wavetable wt_{2049, Shape::sine};
        ChordPlayer player_;
        MarkovChain chain_;
        Ramp gain_ramp_;

        std::atomic<int> chord_ = -1;
        std::atomic<float> gain_ = 0.1f;
        std::atomic<bool> on_ = true;

        std::vector<std::string> root = {"C", "Db", "D", "Eb", "E", "F", "Gb", "G", "Ab", "A", "Bb", "B"};
        std::vector<std::string> quality = {"maj7", "7", "m7", "7alt"};
};

}