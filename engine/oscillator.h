#pragma once
#include <span>

namespace ExplosiveEngine {

class Wavetable;

class Oscillator {
    public:
        Oscillator(const Wavetable* wt, float sample_rate)
                : wt_(wt), sample_rate_(sample_rate) {}
        
        const Wavetable* get_wavetable() const;
        float get_freq() const;
        float get_amplitude() const;

        void set_wavetable(const Wavetable* wt);
        void set_phase(double phase);
        void set_sample_rate(float sample_rate);
        void set_freq(float freq);
        void set_amplitude(float amplitude);
        
        void process(std::span<float> block);

    private:
        const Wavetable* wt_;
        double phase_ = 0.0;
        float sample_rate_;
        float freq_ = 0.0f;
        float amplitude_ = 1.0f;
};

}
