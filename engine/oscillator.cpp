#include <algorithm>
#include <cmath>
#include <span>
#include "oscillator.h"
#include "wavetable.h"

namespace ExplosiveEngine {

// *wt_ cannot be modified; get_wavetable() does not modify wt_
const Wavetable* Oscillator::get_wavetable() const { 
    return wt_;
}

float Oscillator::get_freq() const {
    return freq_;
}

float Oscillator::get_amplitude() const {
    return amplitude_;
}

void Oscillator::set_wavetable(const Wavetable* wt) {
    wt_ = wt;
}

void Oscillator::set_phase(double phase) {
    phase_ = phase - std::floor(phase);     // move into [0, 1)
    phase_ -= static_cast<int>(phase_);     // edge case rounding to 1
}

void Oscillator::set_sample_rate(float sample_rate) {
    sample_rate_ = sample_rate;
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
