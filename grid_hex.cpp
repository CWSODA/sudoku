#include <array>
#include <string>
#include <fstream>
#include <iostream>
#include <bitset>
#include <unordered_set>

#include "grid_hex.hpp"
#include "cell.hpp"
#include "checker.hpp"
#include "emptyhex.hpp"
#include "solver.hpp"

GridStr get_gridhex_str(const GridHex &grid) {
    std::vector<std::string> output;
    output.push_back(
        "╔═══╤═══╤═══╤═══╦═══╤═══╤═══╤═══╦═══╤═══╤═══╤═══╦═══╤═══╤═══╤═══╗");
    for (int y = 0; y < 16; y++) {
        std::string line;
        for (int x = 0; x < 16; x++) {
            if (x % 4 == 0) {
                line += "║";
            } else {
                line += "│";
            }

            char cell;
            int num = grid[x][y];
            if (num == 0) {
                cell = ' ';
            } else if (num <= 9) {
                cell = num + '0';
            } else {
                cell = num - 10 + 'A';
            }
            line += " ";
            line += cell;
            line += " ";
        }
        line += "║";
        output.push_back(line);

        if (y == 15) {
            break;
        }
        if (y % 4 == 3) {
            output.push_back(
                "╠═══╪═══╪═══╪═══╬═══╪═══╪═══╪═══╬═══╪═══╪═══╪═══╬═══╪═══╪═══╪═"
                "══╣");
        } else {
            output.push_back(
                "╟───┼───┼───┼───╫───┼───┼───┼───╫───┼───┼───┼───╫───┼───┼───┼─"
                "──╢");
        }
    }
    output.push_back(
        "╚═══╧═══╧═══╧═══╩═══╧═══╧═══╧═══╩═══╧═══╧═══╧═══╩═══╧═══╧═══╧═══╝");

    return output;
}

std::vector<EmptyHex> calc_empties_hex(const GridHex &grid) {
    // rows
    std::vector<CheckerHex> rows(16);
    std::vector<CheckerHex> cols(16);
    std::vector<CheckerHex> sqrs(16);
    std::vector<Cell> empties;

    // fills taken numbers for rows, columns, and squares
    // notes down empty cells
    for (int y = 0; y < 16; y++) {
        for (int x = 0; x < 16; x++) {
            int num = grid[x][y];

            if (num == 0) {
                empties.push_back(Cell(x, y));
                continue;
            }

            // non-empty cell
            int square = Cell(x, y).square();
            rows[y][num - 1] = true;
            cols[x][num - 1] = true;
            sqrs[square][num - 1] = true;
        }
    }

    std::vector<EmptyHex> output;
    for (size_t i = 0; i < empties.size(); i++) {
        const std::array<CheckerHex, 3> checkers{
            rows[empties[i].y], cols[empties[i].x], sqrs[empties[i].square()]};
        std::bitset<16> pos_bitset = get_possibles_hex(checkers);
        output.push_back(EmptyHex(empties[i], pos_bitset));
    }

    return output;
}

std::vector<int> get_current_possibles_hex(const GridHex &grid, Cursor cursor) {
    // rows
    std::vector<CheckerHex> rows(16);
    std::vector<CheckerHex> cols(16);
    std::vector<CheckerHex> sqrs(16);

    // fills taken numbers for rows, columns, and squares
    for (int y = 0; y < 16; y++) {
        for (int x = 0; x < 16; x++) {
            int num = grid[x][y];

            if (num == 0) continue;

            // non-empty cell
            int square = Cell(x, y).square();
            rows[y][num - 1] = true;
            cols[x][num - 1] = true;
            sqrs[square][num - 1] = true;
        }
    }

    // debug
    Cell cell = Cell(cursor.x, cursor.y);
    const std::array<CheckerHex, 3> checkers{rows[cursor.y], cols[cursor.x],
                                             sqrs[cell.square()]};

    std::bitset<16> bitset = get_possibles_hex(checkers);
    std::vector<int> pos_vec = bitset_to_list(bitset);
    return pos_vec;
}

bool solve_hex(GridHex &grid) {
    // loop until no more empty cells
    while (true) {
        std::vector<EmptyHex> empties = calc_empties_hex(grid);
        if (empties.size() == 0) {
            if (check_gridhex(grid)) break;

            return false;
        }

        // check for easy singles
        // if changed, re-calculate empties
        if (fill_singles_hex(grid, empties)) continue;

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
        EmptyHex tgt = empties[index];
        std::vector<int> guesses = bitset_to_list(tgt.bitset);
        for (auto num : guesses) {
            // make cache to revert
            GridHex cache_grid = grid;
            grid[tgt.pos.x][tgt.pos.y] = num;

            // if valid, then solution is found
            if (solve_hex(grid)) return true;

            // otherwise revert changes and try again
            grid = cache_grid;
        }

        return false;
    }

    return true;
}

bool check_gridhex(const GridHex &grid, bool ignore_empty) {
    std::array<std::bitset<16>, 16> rows, cols, squares;
    for (auto &row : rows) row.reset();
    for (auto &col : cols) col.reset();
    for (auto &sqr : squares) sqr.reset();

    // checks if there are any invalid cells
    for (int y = 0; y < 16; y++) {
        for (int x = 0; x < 16; x++) {
            int num = grid[x][y];

            if (num == 0) {
                if (ignore_empty) continue;
                // else
                return false;
            }

            // checks current column
            if (cols[x].test(num - 1)) return false;
            cols[x].set(num - 1);

            // checks current rows
            if (rows[y].test(num - 1)) return false;
            rows[y].set(num - 1);

            // checks current square
            Cell cell(x, y);
            size_t curr_sq = cell.square();
            if (squares[curr_sq].test(num - 1)) return false;
            squares[curr_sq].set(num - 1);
        }
    }

    // passed all tests, puzzle is solved
    return true;
}

bool fill_singles_hex(GridHex &grid, const std::vector<EmptyHex> &empties) {
    bool has_changed = false;

    for (size_t i = 0; i < empties.size(); i++) {
        Cell cell = empties[i].pos;
        if (empties[i].bitset.count() == 1) {
            grid[cell.x][cell.y] = extract_bitset_num(empties[i].bitset) + 1;
            has_changed = true;
        }
    }

    return has_changed;
}

GridHex initialize_grid_hex() {
    GridHex grid;
    for (int x = 0; x < 16; x++) {
        for (int y = 0; y < 16; y++) {
            // initialized number to avoid undefined behavior
            grid[x][y] = 0;
        }
    }
    return grid;
}

void reset_gridhex(GridHex &grid, const std::vector<Cell> &original_cells) {
    for (size_t x = 0; x < grid.size(); x++) {
        for (size_t y = 0; y < grid[x].size(); y++) {
            if (!Cell(x, y).is_in_vec(original_cells)) {
                grid[x][y] = 0;
            }
        }
    }
}
void save_gridhex_to_file(GridHex &grid, std::string filename) {
    std::fstream file;
    file.open(filename, std::ios::out);
    // std::ios::out allows file creation if no file at path

    for (int y = 0; y < 16; y++) {
        for (int x = 0; x < 16; x++) {
            int num = grid[x][y];
            if (num == 0) {
                file << 'x';
            } else if (num <= 9) {
                file << num;
            } else {
                file << static_cast<char>(num - 10 + 'A');
            }
        }
        file << "\n";
    }
}
void load_gridhex_from_file(GridHex &grid, std::vector<Cell> &original_cells,
                            std::string filename) {
    std::fstream file_stream;
    file_stream.open(filename);
    if (file_stream.fail()) {
        std::cout << "Error opening file: " << filename << std::endl;
        return;
    }

    original_cells.clear();

    // reads file line by line
    std::string line;
    for (int y = 0; y < 16; y++) {
        file_stream >> line;
        if (line.length() < 16) {
            std::cout << "Warning: Line " << y
                      << " does not have enough entries" << std::endl;
            continue;
        } else if (line.length() > 16) {
            std::cout << "Warning: Line " << y << " has more than 16 entries"
                      << std::endl;
        }

        for (int x = 0; x < 16; x++) {
            char c = line.at(x);

            if (std::isdigit(c)) {
                int num = c - '0';
                if (num > 9) {
                    std::cout << "Warning: Invalid number at (" << x << ", "
                              << y << ")" << std::endl;
                }
                grid[x][y] = num;
                original_cells.push_back(Cell(x, y));
            } else if (c == 'x' || c == '.' || c == ' ') {
                grid[x][y] = 0;
            } else if (c >= 'A' && c <= 'G') {
                grid[x][y] = 10 + (c - 'A');
                original_cells.push_back(Cell(x, y));
            } else {
                std::cout << "Warning: Invalid character at (" << x << ", " << y
                          << ")" << std::endl;
            }
        }
    }

    file_stream.close();
}