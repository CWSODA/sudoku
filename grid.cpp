#include <array>
#include <string>
#include <fstream>
#include <iostream>
#include <bitset>
#include <unordered_set>

#include "grid.hpp"
#include "cell.hpp"
#include "checker.hpp"
#include "empty.hpp"
#include "solver.hpp"

// #define DEBUG_CHECK
// #define DEBUG_SOLVER
// #define DEBUG_GUESSER
// #define DEBUG_PAIRING

std::array<std::array<int, 9>, 9> initialize_grid() {
    std::array<std::array<int, 9>, 9> grid;
    for (int x = 0; x < 9; x++) {
        for (int y = 0; y < 9; y++) {
            // initialized number to avoid undefined behavior
            grid[x][y] = 0;
        }
    }
    return grid;
}

void load_grid_from_file(Grid &grid, std::vector<Cell> &original_cells,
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
    for (int y = 0; y < 9; y++) {
        file_stream >> line;
        if (line.length() < 9) {
            std::cout << "Warning: Line " << y << " does not have 9 entries"
                      << std::endl;
            continue;
        } else if (line.length() > 9) {
            std::cout << "Warning: Line " << y << " has more than 9 entries"
                      << std::endl;
        }

        for (int x = 0; x < 9; x++) {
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
            } else {
                std::cout << "Warning: Invalid character at (" << x << ", " << y
                          << ")" << std::endl;
            }
        }
    }

    file_stream.close();
}

GridStr get_grid_str(const Grid &grid) {
    // Sample output
    /*
    ╔═══╤═══╤═══╦═══╤═══╤═══╦═══╤═══╤═══╗
    ║ 9 | 3 | 2 ║ 2 | 1 | 4 ║ 2 | 1 | 4 ║
    ╟───┼───┼───╫───┼───┼───╫───┼───┼───╢
    ║ 9 | 3 | 2 ║ 2 | 1 | 4 ║ 2 | 1 | 4 ║
    ╟───┼───┼───╫───┼───┼───╫───┼───┼───╢
    ║ 9 | 3 | 2 ║ 2 | 1 | 4 ║ 2 | 1 | 4 ║
    ╠═══╪═══╪═══╬═══╪═══╪═══╬═══╪═══╪═══╣
    ║ 9 | 3 | 2 ║ 2 | 1 | 4 ║ 2 | 1 | 4 ║
    ╟───┼───┼───╫───┼───┼───╫───┼───┼───╢
    ║ 9 | 3 | 2 ║ 2 | 1 | 4 ║ 2 | 1 | 4 ║
    ╟───┼───┼───╫───┼───┼───╫───┼───┼───╢
    ║ 9 | 3 | 2 ║ 2 | 1 | 4 ║ 2 | 1 | 4 ║
    ╠═══╪═══╪═══╬═══╪═══╪═══╬═══╪═══╪═══╣
    ║ 9 | 3 | 2 ║ 2 | 1 | 4 ║ 2 | 1 | 4 ║
    ╟───┼───┼───╫───┼───┼───╫───┼───┼───╢
    ║ 9 | 3 | 2 ║ 2 | 1 | 4 ║ 2 | 1 | 4 ║
    ╟───┼───┼───╫───┼───┼───╫───┼───┼───╢
    ║ 9 | 3 | 2 ║ 2 | 1 | 4 ║ 2 | 1 | 4 ║
    ╚═══╧═══╧═══╩═══╧═══╧═══╩═══╧═══╧═══╝
    */
    std::vector<std::string> output;
    output.push_back("╔═══╤═══╤═══╦═══╤═══╤═══╦═══╤═══╤═══╗");
    for (int y = 0; y < 9; y++) {
        std::string line;
        for (int x = 0; x < 9; x++) {
            if (x % 3 == 0) {
                line += "║";
            } else {
                line += "│";
            }

            char cell;
            if (grid[x][y] == 0) {
                cell = ' ';
            } else {
                cell = grid[x][y] + '0';
            }
            line += " ";
            line += cell;
            line += " ";
        }
        line += "║";
        output.push_back(line);

        if (y == 8) {
            break;
        }
        if (y % 3 == 2) {
            output.push_back("╠═══╪═══╪═══╬═══╪═══╪═══╬═══╪═══╪═══╣");
        } else {
            output.push_back("╟───┼───┼───╫───┼───┼───╫───┼───┼───╢");
        }
    }
    output.push_back("╚═══╧═══╧═══╩═══╧═══╧═══╩═══╧═══╧═══╝");

    return output;
}

void save_grid_to_file(Grid &grid, std::string filename) {
    std::fstream file;
    file.open(filename, std::ios::out);
    // std::ios::out allows file creation if no file at path

    for (int y = 0; y < 9; y++) {
        for (int x = 0; x < 9; x++) {
            if (grid[x][y] == -1) {
                file << 'x';
            } else {
                file << grid[x][y];
            }
        }
        file << "\n";
    }
}

void display_gridstr(const GridStr &vec) {
    for (size_t line = 0; line < vec.size(); line++) {
        std::cout << vec[line] << std::endl;
    }
}

void add_cursor_to_gridstr(const Cursor cursor, GridStr &grid_str) {
    // set cursor on grid
    int y = 1 + 2 * cursor.y;
    int x = 2 + 4 * cursor.x;
    grid_str[y] += "←";

    std::string bottom_row(x, ' ');
    bottom_row += "↑";
    grid_str.push_back(bottom_row);

    // add color
    /*
    Colors in these chars
    ┼───╢
    | 4 ║
    ╪═══╣
    */
    // for y: 0->2, 2->4, 4->6
    // for x: 0->4, 4->8, 8->12
    int x_start = 4 * cursor.x;
    int y_start = 2 * cursor.y;
    int x_end = x_start + 5;
    int y_end = y_start + 2;
    for (int y = y_start; y <= y_end; y++) {
        grid_str[y].insert(get_char_index(grid_str[y], x_end), "\033[0m");
        grid_str[y].insert(get_char_index(grid_str[y], x_start), "\033[91m");
    }
}

void output_checker(const Checker &checker) {
    for (int x = 0; x < 9; x++) {
        std::cout << checker[x] << ", ";
    }
    std::cout << std::endl;
}

bool check_grid(const Grid &grid, bool ignore_empty) {
    std::array<std::bitset<9>, 9> rows, cols, squares;
    for (auto &row : rows) row.reset();
    for (auto &col : cols) col.reset();
    for (auto &sqr : squares) sqr.reset();

    // checks if there are any invalid cells
    for (int y = 0; y < 9; y++) {
        for (int x = 0; x < 9; x++) {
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
            size_t curr_sq = find_square(Cell(x, y));
            if (squares[curr_sq].test(num - 1)) return false;
            squares[curr_sq].set(num - 1);
        }
    }

    // passed all tests, puzzle is solved
    return true;
}

std::vector<Empty> calc_empties(const Grid &grid) {
    // rows
    std::vector<Checker> rows(9);
    std::vector<Checker> cols(9);
    std::vector<Checker> sqrs(9);
    std::vector<Cell> empties;

    // fills taken numbers for rows, columns, and squares
    // notes down empty cells
    for (int y = 0; y < 9; y++) {
        for (int x = 0; x < 9; x++) {
            int num = grid[x][y];

            if (num == 0) {
                empties.push_back(Cell(x, y));
                continue;
            }

            // non-empty cell
            int square = find_square(Cell(x, y));
            rows[y][num - 1] = true;
            cols[x][num - 1] = true;
            sqrs[square][num - 1] = true;
        }
    }

    std::vector<Empty> output;
    for (size_t i = 0; i < empties.size(); i++) {
        const std::array<Checker, 3> checkers{rows[empties[i].y],
                                              cols[empties[i].x],
                                              sqrs[find_square(empties[i])]};
        std::bitset<9> pos_bitset = get_possibles(checkers);
        output.push_back(Empty(empties[i], pos_bitset));
    }

    return output;
}

std::vector<int> get_current_possibles(const Grid &grid, Cursor cursor) {
    // rows
    std::vector<Checker> rows(9);
    std::vector<Checker> cols(9);
    std::vector<Checker> sqrs(9);

    // fills taken numbers for rows, columns, and squares
    for (int y = 0; y < 9; y++) {
        for (int x = 0; x < 9; x++) {
            int num = grid[x][y];

            if (num == 0) continue;

            // non-empty cell
            int square = find_square(Cell(x, y));
            rows[y][num - 1] = true;
            cols[x][num - 1] = true;
            sqrs[square][num - 1] = true;
        }
    }

    // debug
    Cell sq = Cell(cursor.x, cursor.y);
    const std::array<Checker, 3> checkers{rows[cursor.y], cols[cursor.x],
                                          sqrs[find_square(sq)]};

    std::bitset<9> bitset = get_possibles(checkers);
    std::vector<int> pos_vec = bitset_to_list(bitset);
    return pos_vec;
}

size_t find_square(Cell cell) {
    // for squares, 0->2, 3->5, 6->8
    // ordered as such:
    // 0,1,2 -> y between 0,2
    // 3,4,5 -> y between 3,5
    // 6,7,8 -> y between 6,8
    int y = cell.y;
    int x = cell.x;
    size_t square;
    if (y <= 2) {
        if (x <= 2)
            square = 0;
        else if (x <= 5)
            square = 1;
        else
            square = 2;
    } else if (y <= 5) {
        if (x <= 2)
            square = 3;
        else if (x <= 5)
            square = 4;
        else
            square = 5;
    } else {
        if (x <= 2)
            square = 6;
        else if (x <= 5)
            square = 7;
        else
            square = 8;
    }

    return square;
}

void reset_grid(Grid &grid, const std::vector<Cell> &original_cells) {
    for (size_t x = 0; x < grid.size(); x++) {
        for (size_t y = 0; y < grid[x].size(); y++) {
            if (!Cell(x, y).is_in_vec(original_cells)) {
                grid[x][y] = 0;
            }
        }
    }
}

// =========================================
// || 9 | 8 | 9 || 9 | 8 | 9 || 9 | 8 | 9 ||
// || - + - + - || - + - + - || - + - + - ||
// || 9 | 8 | 9 || 9 | 8 | 9 || 9 | 8 | 9 ||
// || - + - + - || - + - + - || - + - + - ||
// || 9 | 8 | 9 || 9 | 8 | 9 || 9 | 8 | 9 ||
// ||===+===+===++===+===+===++===+===+===||
// || 9 | 8 | 9 || 9 | 8 | 9 || 9 | 8 | 9 ||
// || - + - + - || - + - + - || - + - + - ||
// || 9 | 8 | 9 || 9 | 8 | 9 || 9 | 8 | 9 ||
// || - + - + - || - + - + - || - + - + - ||
// || 9 | 8 | 9 || 9 | 8 | 9 || 9 | 8 | 9 ||
// ||===+===+===||===+===+===||===+===+===||
// || 9 | 8 | 9 || 9 | 8 | 9 || 9 | 8 | 9 ||
// || - + - + - || - + - + - || - + - + - ||
// || 9 | 8 | 9 || 9 | 8 | 9 || 9 | 8 | 9 ||
// || - + - + - || - + - + - || - + - + - ||
// || 9 | 8 | 9 || 9 | 8 | 9 || 9 | 8 | 9 ||
// =========================================