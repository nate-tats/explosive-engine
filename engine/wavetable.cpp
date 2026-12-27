#include <algorithm>
#include <cmath>
#include <cstddef>
#include <numbers>
#include <vector>
#include "engine/wavetable.h"

namespace ExplosiveEngine {

Wavetable::Wavetable(std::size_t size, Shape shape) {
    table_.assign(std::max(size, static_cast<std::size_t>(2)), 0.0f);
    shape_ = shape;

    switch(shape_) {
        case Shape::sine:
            for (unsigned i = 0; i < table_.size(); i++)
                table_[i] = static_cast<float>(std::sin(2*std::numbers::pi *
                            i / static_cast<double>(table_.size()-1)));
            break;
    }
}

std::size_t Wavetable::get_size() const {
    return table_.size();
}

Shape Wavetable::get_shape() const {
    return shape_;
}

// read wavetable with linear interpolation
// length of waveform is table_.size() - 1 (extra sample at end)
float Wavetable::read(double phase) const {
    phase *= static_cast<double>(table_.size()-1);     
    int index = static_cast<int>(phase);
    float frac = static_cast<float>(phase - index);
    return table_[index] + frac * (table_[index+1] - table_[index]);    
}

}
