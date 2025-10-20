#pragma once

#include <bitset>

#include "cell.hpp"

class Empty {
   public:
    Cell pos;
    std::bitset<9> bitset;

    Empty(Cell cell, std::bitset<9> bitset) : pos(cell), bitset(bitset) {}
};

template <size_t N>
inline int extract_bitset_num(const std::bitset<N>& set) {
    if (set.count() == 0) return -1;

    for (size_t i = 0; i < N; i++) {
        if (set.test(i)) {
            return i;
        }
    }
    return -1;
}