#include <algorithm>
#include <cmath>
#include <span>
#include "engine/oscillator.h"
#include "engine/wavetable.h"

namespace ExplosiveEngine {

void Oscillator::set_wavetable(const Wavetable* wt) {
    wt_ = wt;
}

void Oscillator::set_phase(double phase) {  // best to use double precision for phase
    phase_ = phase - std::floor(phase);     // move into [0, 1)
    phase_ -= static_cast<int>(phase_);     // edge case rounding to 1
}

void Oscillator::set_freq(float freq) {
    freq_ = freq;
}

void Oscillator::set_amplitude(float amplitude) {
    amplitude_ = std::clamp(amplitude, 0.0f, 1.0f);
}

void Oscillator::process(std::span<float> block) {
    if (wt_ == nullptr) return;
    for (auto &sample : block) {
        sample += amplitude_ * wt_->read(phase_);
        phase_ += freq_ / sample_rate_; 
        phase_ -= std::floor(phase_);
        phase_ -= static_cast<int>(phase_);
    }
}

}
