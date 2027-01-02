#pragma once
#include <cstddef>
#include <vector>

namespace ExplosiveEngine {

enum class Shape { sine };

class Wavetable {
    public:
        Wavetable(std::size_t size, Shape shape);
        float read(double phase) const;

    private:
        Shape shape_;
        std::vector<float> table_;
};

}
