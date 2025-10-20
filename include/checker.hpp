#pragma once

#include <array>
#include <vector>
#include <bitset>

using Checker = std::bitset<9>;
using CheckerHex = std::bitset<16>;

// checks if a checker has only one option
// returns number if true, returns -1 otherwise
std::bitset<9> get_possibles(std::array<Checker, 3> checkers);
std::bitset<16> get_possibles_hex(std::array<CheckerHex, 3> checkers);

template <std::size_t N>
std::vector<int> bitset_to_list(const std::bitset<N>& set) {
    std::vector<int> output;

    for (size_t i = 0; i < N; i++) {
        if (set.test(i)) {
            output.push_back(i + 1);
        }
    }

    return output;
}

bool vec_int_contains(std::vector<int>& vec, int target);
