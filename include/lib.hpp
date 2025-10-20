#pragma once

#include <string>

struct Cursor {
    int x = 0, y = 0;

    void set_limit(int limit) {
        _limit = limit - 1;
        x = 0;
        y = 0;
    }

    void limit_bounds() {
        if (x < 0) {
            x = 0;
        } else if (x > _limit) {
            x = _limit;
        }
        if (y < 0) {
            y = 0;
        } else if (y > _limit) {
            y = _limit;
        }
    }

    std::string display() {
        std::string output = "(";
        output += std::to_string(x + 1) + ", " + std::to_string(y + 1) + ")";
        return output;
    }

   private:
    int _limit = 8;
};

enum class Key {
    UP,
    DOWN,
    LEFT,
    RIGHT,
};

char get_key();
void process_key(Key dir, Cursor& cursor);

size_t get_char_index(const std::string& str, size_t index);

inline std::string list_display(const std::vector<int>& vec) {
    std::string output;
    for (size_t x = 0; x < vec.size(); x++) {
        if (vec[x] >= 10)
            output += static_cast<char>(vec[x] - 10 + 'A');
        else
            output += std::to_string(vec[x]);
        output += ", ";
    }
    if (!vec.empty()) {
        output.pop_back();
        output.pop_back();
    }
    return output;
}