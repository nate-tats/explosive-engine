#pragma once
#include <cstddef>
#include <vector>

namespace ExplosiveEngine {

enum class Shape { sine };

class Wavetable {
    public:
        Wavetable(std::size_t size, Shape shape);
        std::size_t get_size() const;
        Shape get_shape() const;
        float read(double phase) const;

    private:
        Shape shape_;
        std::vector<float> table_;
};

}
