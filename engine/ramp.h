#pragma once

namespace ExplosiveEngine {

class Ramp {
    public:
        Ramp(float sample_rate) : sample_rate_(sample_rate) {}
        float get_target();
        void set_ramp(float target, float duration);
        void set_current(float current);
        float step();

    private:
        float sample_rate_;
        float target_ = 0;
        float current_ = 0;
        float increment_;
        int steps_remaining_ = 0;

};

}