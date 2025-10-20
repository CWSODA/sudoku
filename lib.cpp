#include <termios.h>
#include <unistd.h>
#include <iostream>
#include <utf8cpp/utf8.h>

#include "lib.hpp"

void process_key(Key dir, Cursor &cursor) {
    switch (dir) {
        case Key::UP:
            cursor.y -= 1;
            break;
        case Key::DOWN:
            cursor.y += 1;
            break;
        case Key::LEFT:
            cursor.x -= 1;
            break;
        case Key::RIGHT:
            cursor.x += 1;
            break;
    };

    cursor.limit_bounds();
}

char get_key() {
    struct termios old, config;

    char buf = 0;

    tcgetattr(STDIN_FILENO, &config);
    old = config;
    config.c_lflag &= ~(ECHO | ICANON);
    tcsetattr(STDIN_FILENO, TCSANOW, &config);

    read(STDIN_FILENO, &buf, 1);

    // restore
    tcsetattr(STDIN_FILENO, TCSANOW, &old);

    return buf;
}

// finds byte distance since some symbols are 3 bytes long
size_t get_char_index(const std::string &str, size_t index) {
    auto iter = str.begin();
    size_t c_count = 0;

    while (iter != str.end() && c_count < index) {
        utf8::next(iter, str.end());  // advance to next point
        c_count++;
    }

    return std::distance(str.begin(), iter);
}