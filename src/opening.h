#ifndef OPENING_H
#define OPENING_H

#include <string>
#include <vector>
#include "move.h"

struct opening_t {
    std::string name;
    std::vector<std::string> moves;
    std::vector<move_t> moves_mtype;
    bool is_disproved;

    opening_t(std::string name, std::vector<std::string> moves);
    std::vector<move_t> to_move();
    int moves_match(const std::vector<move_t>& hist_moves);
};

struct openingBook_t{
    std::vector<opening_t> openings;

    openingBook_t();
    std::vector<move_t> available_opening_moves(const std::vector<move_t> &history);
};

#endif
