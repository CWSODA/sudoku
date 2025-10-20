#include <unordered_set>

#include "solver.hpp"
#include "cell.hpp"
#include "empty.hpp"
#include "grid.hpp"
#include "checker.hpp"

// #define DEBUG_CHECK
// #define DEBUG_SOLVER
// #define DEBUG_GUESSER
// #define DEBUG_PAIRING

bool fill_singles(Grid& grid, const std::vector<Empty>& empties) {
    bool has_changed = false;

    for (size_t i = 0; i < empties.size(); i++) {
        Cell cell = empties[i].pos;

#ifdef DEBUG_SOLVER
        std::cout << cell.display() << ": "
                  << list_display(bitset_to_list(empties[i].bitset))
                  << std::endl;
#endif
        if (empties[i].bitset.count() == 1) {
            grid[cell.x][cell.y] = extract_bitset_num(empties[i].bitset) + 1;
            has_changed = true;
        }
    }

    return has_changed;
}

bool solve_grid(Grid& grid, int n_guess) {
    // loop until no more empty cells
    while (true) {
        std::vector<Empty> empties = calc_empties(grid);
        if (empties.size() == 0) {
            if (check_grid(grid)) break;

            return false;
        }

        // check for easy singles
        // if changed, re-calculate empties
        if (fill_singles(grid, empties)) continue;

#ifdef DEBUG_GUESSER
        std::cout << "Moving to pairing..." << std::endl;
#endif

        // find naked pairs i,j that are in the same row/col/sq
        for (size_t i = 0; i < empties.size() - 1; i++) {
            Empty one = empties[i];
            for (size_t j = i + 1; j < empties.size(); j++) {
                Empty two = empties[j];

                // bitset must be count of two for pairs
                auto union_bitset = one.bitset | two.bitset;
                if (union_bitset.count() != 2) continue;

                // remove pair from other columns
                if (one.pos.x == two.pos.x) {
#ifdef DEBUG_PAIRING
                    std::cout << "Paired column: " << one.pos.display()
                              << two.pos.display() << std::endl;
#endif
                    remove_bitset_from_col(empties, one.bitset,
                                           static_cast<size_t>(one.pos.x),
                                           std::unordered_set<size_t>{i, j});
                }
                // remove pair from other rows
                else if (one.pos.y == two.pos.y) {
#ifdef DEBUG_PAIRING
                    std::cout << "Paired row: " << one.pos.display()
                              << two.pos.display() << std::endl;
#endif
                    remove_bitset_from_row(empties, one.bitset,
                                           static_cast<size_t>(one.pos.y),
                                           std::unordered_set<size_t>{i, j});
                }
                // remove pair from other squares
                if (find_square(one.pos) == find_square(two.pos)) {
#ifdef DEBUG_PAIRING
                    std::cout << "Paired square: " << one.pos.display()
                              << two.pos.display() << std::endl;
#endif
                    remove_bitset_from_square(empties, one.bitset,
                                              find_square(one.pos),
                                              std::unordered_set<size_t>{i, j});
                }
            }
        }
        if (fill_singles(grid, empties)) {
            if (!check_grid(grid, true)) {
#ifdef DEBUG_SOLVER
                std::cout << "Invalid cells" << std::endl;
#endif
                return false;
            }
            continue;
        }

        // Move on to guessing
        // choses shortest empty to guess
        size_t min_bitset = INT_MAX;
        size_t index = 0;
        for (size_t i = 0; i < empties.size(); i++) {
            size_t length = empties[i].bitset.count();
            if (length == 2) {
                index = i;
                break;
            }
            if (length < min_bitset) {
                min_bitset = length;
                index = i;
            }
        }

        // Guess bitset
#ifdef DEBUG_GUESSER
        std::cout << "Guessing level: " << n_guess << std::endl;
#endif
        Empty tgt = empties[index];
        std::vector<int> guesses = bitset_to_list(tgt.bitset);
        for (auto num : guesses) {
            // make cache to revert
            Grid cache_grid = grid;
            grid[tgt.pos.x][tgt.pos.y] = num;

            // if valid, then solution is found
            if (solve_grid(grid, n_guess + 1)) return true;

            // otherwise revert changes and try again
#ifdef DEBUG_GUESSER
            std::cout << "Reverting changes on level: " << n_guess << std::endl;
#endif
            grid = cache_grid;
        }

        return false;
    }

    return true;
}