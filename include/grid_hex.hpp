#pragma once

#include <array>
#include <string>
#include <vector>

#include "lib.hpp"
#include "cell.hpp"
#include "emptyhex.hpp"

using GridStr = std::vector<std::string>;
using GridHex = std::array<std::array<int, 16>, 16>;

GridHex initialize_grid_hex();

// file loading
void load_gridhex_from_file(GridHex &grid_hex,
                            std::vector<Cell> &original_cells,
                            std::string filename);
void save_gridhex_to_file(GridHex &GridHex, std::string filename);

// display functions
GridStr get_gridhex_str(const GridHex &GridHex);

/* GAMEPLAY */
// set ignore_empty to true to check for conflicts
bool check_gridhex(const GridHex &grid, bool ignore_empty = false);
bool solve_hex(GridHex &grid);

// resets GridHexs, clears non-original cells
void reset_gridhex(GridHex &GridHex, const std::vector<Cell> &original_cells);

std::vector<int> get_current_possibles_hex(const GridHex &GridHex,
                                           Cursor cursor);
// std::vector<EmptyHex> calc_empties_hex(const GridHex &grid);
bool fill_singles_hex(GridHex &grid, const std::vector<EmptyHex> &empties);
