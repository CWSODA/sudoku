#pragma once

#include <array>
#include <string>
#include <vector>

#include "lib.hpp"
#include "cell.hpp"
#include "empty.hpp"

using Grid = std::array<std::array<int, 9>, 9>;
using GridStr = std::vector<std::string>;

std::array<std::array<int, 9>, 9> initialize_grid();

// file loading
void load_grid_from_file(Grid &grid, std::vector<Cell> &original_cells,
                         std::string filename);
void save_grid_to_file(Grid &grid, std::string filename);

// display functions
GridStr get_grid_str(const Grid &grid);
void display_gridstr(const GridStr &vec);
void add_cursor_to_gridstr(const Cursor cursor, GridStr &grid_str);

/* GAMEPLAY */
// set ignore_empty to true to check for conflicts
bool check_grid(const Grid &grid, bool ignore_empty = false);

// resets grids, clears non-original cells
void reset_grid(Grid &grid, const std::vector<Cell> &original_cells);

std::vector<int> get_current_possibles(const Grid &grid, Cursor cursor);
std::vector<Empty> calc_empties(const Grid &grid);

// misc
size_t find_square(Cell cell);