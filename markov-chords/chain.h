#pragma once
#include <cstdint>
#include <random>
#include <vector>

namespace ExplosiveEngine {
    
class MarkovChain {
    public:
        MarkovChain();
        int step();
        void seed(std::uint32_t seed);

    private:
        void my_transition();
        std::vector<std::discrete_distribution<int>> transition;
        std::mt19937 rng;
        int cur = -1;
};

}