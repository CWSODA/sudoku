#pragma once

#include <bitset>

#include "cell.hpp"

class EmptyHex {
   public:
    Cell pos;
    std::bitset<16> bitset;

    EmptyHex(Cell cell, std::bitset<16> bitset) : pos(cell), bitset(bitset) {}
};