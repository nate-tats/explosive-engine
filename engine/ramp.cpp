#include "engine/ramp.h"

namespace ExplosiveEngine {

float Ramp::get_target() {
    return target_;
}

void Ramp::set_ramp(float target, float duration) {
    target_ = target;
    steps_remaining_ = static_cast<int>(duration * sample_rate_);
    increment_ = (target_ - current_) / static_cast<float>(steps_remaining_);
}

// calling this breaks the ramp
void Ramp::set_current(float current) {
    current_ = current;
}

float Ramp::step() {
    if (steps_remaining_ == 0)
        return current_;
    else if (steps_remaining_ == 1)
        current_ = target_;
    else
        current_ += increment_;

    --steps_remaining_;
    return current_;
}

}