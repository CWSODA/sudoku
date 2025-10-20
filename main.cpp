#include <iostream>
#include <fstream>
#include <termios.h>
#include <filesystem>

#include "grid.hpp"
#include "grid_hex.hpp"
#include "lib.hpp"
#include "cell.hpp"
#include "solver.hpp"

int main() {
    // set up grid
    Grid grid = initialize_grid();
    GridHex gridhex = initialize_grid_hex();
    std::vector<Cell> original_cells;
    std::vector<Cell> original_cells_hex;
    load_grid_from_file(grid, original_cells, "../puzzles/hard3.txt");
    load_gridhex_from_file(gridhex, original_cells_hex,
                           "../puzzles/hex/store.txt");

    display_gridstr(get_gridhex_str(gridhex));

    Cursor cursor;
    GridStr grid_str = get_grid_str(grid);
    add_cursor_to_gridstr(cursor, grid_str);

    std::cout << "\033[34mSUDOKU\033[0m - press (h) for help" << std::endl;
    display_gridstr(grid_str);

    // toggles
    bool is_clue = false;
    bool is_hex = false;

    while (true) {
        char c = get_key();
        // check for escape sequence arrow keys
        if (c == '\033') {  // input direction, changes cursor
            get_key();
            switch (get_key()) {
                case 'A':
                    process_key(Key::UP, cursor);
                    break;
                case 'B':
                    process_key(Key::DOWN, cursor);
                    break;
                case 'C':
                    process_key(Key::RIGHT, cursor);
                    break;
                case 'D':
                    process_key(Key::LEFT, cursor);
                    break;
            }
        } else if (c == 'q' || c == 'Q') {  // quits program
            return 0;
        } else if (c == 's') {  // saves file
            save_grid_to_file(grid, "../save.txt");
        } else if (c == 'S') {  // saves file to specified location
            std::string path;
            std::cout << "Please enter location to save file to (creates file "
                         "if no file at path): ";
            std::cin >> path;
            save_grid_to_file(grid, path);
        } else if (c == 'L' || c == 'l') {  // loads file
            std::string path;
            std::cout << "Please enter the file to load: ";
            std::cin >> path;
            if (is_hex) {
                load_gridhex_from_file(gridhex, original_cells_hex, path);
            } else {
                load_grid_from_file(grid, original_cells, path);
            }
        } else if (c == 'l') {  // loads random file from folder
            std::string path = "../puzzles";

        } else if (c == 'R' || c == 'r') {  // resets all non-original digits
            if (!is_hex)
                reset_grid(grid, original_cells);
            else
                reset_gridhex(gridhex, original_cells_hex);
        } else if (c == 'c') {  // gives clues as to possible digits
            is_clue = !is_clue;
        } else if (c == 'x' || c == 'X') {  // solve puzzle
            std::cout << "Solving puzzle..." << std::endl;
            if (is_hex)
                solve_hex(gridhex);
            else
                solve_grid(grid, 0);
        } else if (c == 'H') {
            is_hex = !is_hex;
            if (is_hex)
                cursor.set_limit(16);
            else
                cursor.set_limit(9);
        } else if (c == 'h') {
            // gives help menu
            std::cout << "\
Help Menu:\n\
(q): quits program\n\
(l): loads puzzle from path\n\
(s): saves file to save.txt\n\
(S): saves file to specified path\n\
(c): provides clues, shows possible digits for cell pointed by cursor\n\
(r): resets the currently loaded grid to initial state\n\
(x): solves the puzzle automatically\n\
(H): changes to hex-sudoku mode\n\
(gameplay): use arrow keys to move red cursor, fill cells with numbers\n\
(h): shows this menu\n";
        } else if (std::isdigit(c)) {
            if (!is_hex && Cell(cursor.x, cursor.y).is_in_vec(original_cells)) {
                continue;
            }
            if (is_hex &&
                Cell(cursor.x, cursor.y).is_in_vec(original_cells_hex)) {
                continue;
            }
            int num = c - '0';
            if (num >= 0 && num <= 9) {
                if (!is_hex)
                    grid[cursor.x][cursor.y] = num;
                else
                    gridhex[cursor.x][cursor.y] = num;
            }
        } else if (is_hex && c >= 'A' && c <= 'G') {
            if (Cell(cursor.x, cursor.y).is_in_vec(original_cells_hex)) {
                continue;
            }
            int num = 10 + c - 'A';
            gridhex[cursor.x][cursor.y] = num;

        } else {
            // do nothing
        }

        /* DRAW GRID */
        std::vector<int> possibles;
        if (!is_hex) {
            grid_str = get_grid_str(grid);

            // see if victorious
            if (check_grid(grid)) {
                grid_str.push_back("Congrats! The puzzle is solved!");
            } else if (!check_grid(grid, true)) {
                grid_str.push_back("The puzzle is invalid!");
            }

            if (is_clue) {
                possibles = get_current_possibles(grid, cursor);
            }
        } else {
            grid_str = get_gridhex_str(gridhex);
            grid_str.push_back("IN HEX MODE (enter capital A->G to fill)");

            // see if victorious
            if (check_gridhex(gridhex)) {
                grid_str.push_back("Congrats! The puzzle is solved!");
            } else if (!check_gridhex(gridhex, true)) {
                grid_str.push_back("The puzzle is invalid!");
            }

            if (is_clue) {
                possibles = get_current_possibles_hex(gridhex, cursor);
            }
        }

        // display grid
        std::cout << "\033[34mSUDOKU\033[0m - press (h) for help" << std::endl;
        add_cursor_to_gridstr(cursor, grid_str);
        display_gridstr(grid_str);

        if (is_clue) {
            std::cout << "Possible numbers: " << list_display(possibles)
                      << std::endl;
        }
    }

    return 0;
}