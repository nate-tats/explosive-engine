#include <cstddef>
#include <cstdint>
#include <random>
#include <vector>
#include "markov-chords/chain.h"

namespace ExplosiveEngine {

MarkovChain::MarkovChain() {
    rng.seed((std::random_device{}()));
    my_transition();
}

// seed and reset chain
void MarkovChain::seed(std::uint32_t seed) {
    rng.seed((seed));
    cur = -1;
}

int MarkovChain::step() {
    if (cur == -1)
        cur = static_cast<int>(rng() % (transition.size()));
    else
        cur = transition[cur](rng);

    return cur;
}

int MarkovChain::get_cur() {
    return cur;
}

// my transition matrix
void MarkovChain::my_transition() {

    // each vector represents the current quality - maj7, dom7, min7, alt7.
    // then [row] is the next quality, root moves up [col] half steps
    std::vector<std::vector<int>> v = {
        { 0, 5, 7, 7, 8, 9, 9, 6, 9, 8, 5, 10,  // to maj7
        3, 6, 4, 6, 7, 4, 9, 3, 6, 7, 8, 8,     // to dom7
        5, 1, 3, 6, 2, 9, 6, 7, 6, 4, 6, 5,     // to min7
        8, 4, 4, 3, 5, 6, 7, 8, 4, 6, 2, 6 },   // to alt7
        { 1, 6, 10, 5, 5, 9, 7, 4, 7, 5, 7, 9,  // etc.
        0, 5, 7, 8, 2, 2, 5, 3, 7, 3, 4, 7,
        2, 3, 4, 5, 8, 6, 4, 2, 6, 3, 1, 9,
        9, 3, 7, 5, 7, 6, 8, 3, 5, 7, 5, 8 },
        { 4, 5, 2, 6, 7, 5, 8, 10, 8, 7, 4, 8,
        4, 9, 4, 8, 5, 9, 7, 2, 8, 6, 7, 9,
        0, 4, 5, 7, 8, 10, 7, 4, 8, 8, 6, 9,
        6, 8, 8, 4, 5, 9, 5, 7, 4, 8, 7, 8 },  
        { 1, 4, 3, 5, 6, 10, 6, 7, 6, 6, 8, 9,
        0, 2, 4, 1, 1, 4, 2, 3, 3, 5, 2, 6,
        0, 2, 3, 4, 5, 10, 7, 6, 4, 6, 5, 6,
        0, 4, 3, 5, 2, 8, 1, 4, 4, 4, 5, 7 }
    };

    transition.clear();
    for (int quality = 0; quality < 4; quality++) {
        for (int root = 0; root < 12; root++) {
            std::discrete_distribution<int> dist(v[quality].begin(), v[quality].end());
            transition.push_back(dist);
            for (int i = 0; i < 4; i++) {   // for each sub-row, move the last element to the start
                v[quality].insert(v[quality].begin() + 12*i, v[quality][12*i+11]);
                v[quality].erase(v[quality].begin() + 12*(i+1));
            }
        }
    }

}

}