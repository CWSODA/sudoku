#pragma once

#include <vector>

class Cell {
   public:
    int x, y;

    Cell(int input_x, int input_y) {
        x = input_x;
        y = input_y;
    };

    std::string display() {
        return "(" + std::to_string(x) + ", " + std::to_string(y) + ")";
    }

    bool operator==(const Cell& other) const {
        return x == other.x && y == other.y;
    }

    bool is_in_vec(const std::vector<Cell>& vec) {
        for (size_t x = 0; x < vec.size(); x++) {
            if (vec[x] == *this) {
                return true;
            }
        }
        return false;
    }

    size_t square() {
        // hex
        // 1 2 3 4 5 6 7 8 9 A B C D E F G
        // 0.      1.      2.      3.
        // 1
        // 2
        int column = std::floor(x / 4.0f);
        int row = std::floor(y / 4.0f);
        return column + 4 * row;
    }
};