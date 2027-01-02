#include <algorithm>
#include <atomic>
#include <span>
#include <string>
#include <vector>
#include "engine/ramp.h"
#include "engine/wavetable.h"
#include "markov-chords/chain.h"
#include "markov-chords/generator.h"
#include "markov-chords/player.h"

namespace ExplosiveEngine {

std::string ChordGenerator::get_chord_name() {
    int chord = chord_.load();
    if (chord == -1)
        return "No chord";
    else
        return root[chord % 12] + quality[chord / 12];
}

void ChordGenerator::next() {
    chord_ = chain_.step();
}

void ChordGenerator::set_gain(float gain) {
    gain_.store(std::clamp(gain, 0.0f, 1.0f));
}

void ChordGenerator::set_on(bool on) {
    on_.store(on);
}

void ChordGenerator::process(std::span<float> block) {
    // check atomics - on, gain, chord
    float target = on_.load() ? gain_.load() : 0.0f;
    if (target != gain_ramp_.get_target())
        gain_ramp_.set_ramp(target, 0.05f);
    if (chord_ != player_.get_chord()) {
        player_.set_chord(chord_);
    }
    // clear buffer, fill and scale samples
    std::ranges::fill(block, 0);
    player_.process(block);
    for (auto &sample : block)
        sample *= gain_ramp_.step();
}

}