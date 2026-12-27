#include <cstddef>
#include <cmath>
#include <span>
#include <vector>
#include "engine/oscillator.h"
#include "player.h"

namespace ExplosiveEngine {

ChordPlayer::ChordPlayer(int num_oscs, const Wavetable* wt, float sample_rate) {
    for (int i = 0; i < num_oscs; i++) {
        osc_bank_.emplace_back(wt, sample_rate);
    }
    my_voicings();  // if voicings become dynamic/more complex, this should become its own object
}

// chord is from 0 to 47, as in MarkovChain
void ChordPlayer::set_chord(int chord) {
    if (num_active_ != voicing_[chord].size()) {   // adjust gains if needed 
        num_active_ = std::min(voicing_[chord].size(), osc_bank_.size());
        set_gain(gain_);
    }
    for (std::size_t i = 0; i < num_active_; i++) {
        float freq = midi_to_freq(voicing_[chord][i]);
        osc_bank_[i].set_freq(freq);
    }
}

// assumes osc freqs are sorted in ascending order
void ChordPlayer::set_gain(float gain) {
    gain_ = gain;
    for (std::size_t i = 0; i < num_active_; i++) {
        float x =   std::log(0.5f) * static_cast<float>(i) /
                    std::max(static_cast<float>(num_active_ - 1), 1.0f);
        osc_bank_[i].set_amplitude(gain_ * std::exp(x));
    }
}

void ChordPlayer::set_wavetable(const Wavetable* wt) {
    for (auto &osc : osc_bank_)
        osc.set_wavetable(wt);
}

void ChordPlayer::process(std::span<float> block) {
    for (std::size_t i = 0; i < num_active_; i++)
        osc_bank_[i].process(block);
}

float ChordPlayer::midi_to_freq(int midi) {
    return 440.0f * static_cast<float>(std::pow(2, (static_cast<float>(midi) - 69.0f) / 12));
}

// base voicings: 1-3-7-9-5 is used for roots 0-3, 10-11; 1-7-3-5-9 is used for the rest
void ChordPlayer::my_voicings() {
    std::vector<std::vector<int>> bv = {{48, 52, 59, 62, 67}, {36, 47, 52, 55, 62}};

    for (int quality = 0; quality < 4; quality++) {         // for each quality
        if (quality == 1) {                                 // alter base voicings
            bv[0][2]--; bv[0][4] += 2;
            bv[1][1]--; bv[1][3] += 2;
        } else if (quality == 2) {
            bv[0][1]--; bv[0][4] -= 2;
            bv[1][2]--; bv[1][3] -= 2;
        } else if (quality == 3) {
            bv[0][1]++; bv[0][3]++; bv[0][4]++;
            bv[1][2]++; bv[1][3]++; bv[1][4]++;
        }
        for (int root = 0; root < 12; root++) {
            int type = (root >= 4 && root <= 10);
            std::vector<int> v = bv[type];                  // choose + pitch up/down
            int offset = -12 * (root == 10 || root == 11);
            for (auto &n : v)
                n += root + offset;
            voicing_.push_back(v);
        }
    }
}

}