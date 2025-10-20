#include <string>
#include <unordered_set>

#include "empty.hpp"
#include "grid.hpp"

// fills in empties with single possibilities
// returns if the grid has been changed
bool fill_singles(Grid& grid, const std::vector<Empty>& empties);

template <size_t N>
void remove_bitset_from_col(std::vector<Empty>& empties,
                            const std::bitset<N>& bitset, size_t col,
                            const std::unordered_set<size_t>& ignore) {
    for (size_t i = 0; i < empties.size(); i++) {
        // ignore original empties
        if (ignore.contains(i)) continue;

        // ignore values from different cols
        if (static_cast<size_t>(empties[i].pos.x) != col) continue;

        // remove bitset from empties
        empties[i].bitset &= ~bitset;
    }
}

template <size_t N>
void remove_bitset_from_row(std::vector<Empty>& empties,
                            const std::bitset<N>& bitset, size_t row,
                            const std::unordered_set<size_t>& ignore) {
    for (size_t i = 0; i < empties.size(); i++) {
        // ignore original empties
        if (ignore.contains(i)) continue;

        // ignore values from different rows
        if (static_cast<size_t>(empties[i].pos.y) != row) continue;

        // remove bitset from empties
        empties[i].bitset &= ~bitset;
    }
}

template <size_t N>
void remove_bitset_from_square(std::vector<Empty>& empties,
                               const std::bitset<N>& bitset, size_t square,
                               const std::unordered_set<size_t>& ignore) {
    for (size_t i = 0; i < empties.size(); i++) {
        // ignore original empties
        if (ignore.contains(i)) continue;

        // ignore values from different squares
        if (find_square(empties[i].pos) != square) continue;

        // remove bitset from empties
        empties[i].bitset &= ~bitset;
    }
}

// solver, returns false if logical rules lead to invalid cells
// takes the number of guess recursives
bool solve_grid(Grid& grid, int n_guess);