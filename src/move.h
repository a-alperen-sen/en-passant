#ifndef MOVE_H
#define MOVE_H

#include <array>
#include <string>

struct move_t {
    bool is_promotion;
    char promote_to;  // 'q', 'r', 'b', 'n' for queen, rook, bishop, knight
    std::array<int, 4> move;
    float value;

    move_t();  // Default constructor for killer moves table
    move_t(int x0, int y0, int x, int y);
    std::string to_string() const;
    void play(const std::string path) const;

    bool operator==(const move_t& other) const;
};

#endif
