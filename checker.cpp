#include "checker.hpp"

std::bitset<9> get_possibles(std::array<Checker, 3> checkers) {
    // bit flip shows all unused numbers
    // returns the unused num if there is only one possibility
    for (auto& checker : checkers) {
        checker.flip();
        if (checker.count() == 1) return checker;
    }

    // checks for matching numbers
    std::bitset<9> output = checkers[0] & checkers[1] & checkers[2];

    return output;
}

std::bitset<16> get_possibles_hex(std::array<CheckerHex, 3> checkers) {
    // bit flip shows all unused numbers
    // returns the unused num if there is only one possibility
    for (auto& checker : checkers) {
        checker.flip();
        if (checker.count() == 1) return checker;
    }

    // checks for matching numbers
    std::bitset<16> output = checkers[0] & checkers[1] & checkers[2];

    return output;
}

bool vec_int_contains(std::vector<int>& vec, int target) {
    for (size_t x = 0; x < vec.size(); x++) {
        if (vec[x] == target) return true;
    }
    return false;
}