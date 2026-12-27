#pragma once
#include <span>

namespace ExplosiveEngine {

class Wavetable;

class Oscillator {
    public:
        Oscillator(Wavetable* wt, float sample_rate)
                : wt_(wt), sample_rate_(sample_rate) {}
        
        const Wavetable* get_wavetable() const ;
        double get_phase() const ;
        float get_freq() const ;
        float get_amplitude() const ;

        void set_wavetable(Wavetable* wt);
        void set_phase(double phase);
        void set_freq(float freq);
        void set_amplitude(float amplitude);
        
        void process(std::span<float> block);

    private:
        const Wavetable* wt_;
        double phase_ = 0.0;
        float sample_rate_ = 48000.0f;
        float freq_ = 0.0f;
        float amplitude_ = 1.0f;
};

}
