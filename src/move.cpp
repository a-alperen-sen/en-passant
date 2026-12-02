#include "move.h"

#include <fstream>
#include <string>

//move_t default constructor (for killer moves table)
move_t::move_t()
    : is_promotion{false}, promote_to{'q'}, move{-1, -1, -1, -1}, value{0} {}

//move_t constructor
move_t::move_t(int x0, int y0, int x, int y)
    : is_promotion{false}, promote_to{'q'}, move{x0, y0, x, y}, value {0} {}

//move to string
std::string move_t::to_string() const {

    int rank1 = 8 - move[0];
    char file1 = 'a' + move[1];
    int rank2 = 8 - move[2];
    char file2 = 'a' + move[3];

    std::string out =   std::string{file1} + std::to_string(rank1)
                        + std::string{file2} + std::to_string(rank2);

    if (is_promotion) {
        out += promote_to;
    }

    return out;
}

//outputs string version
void move_t::play(const std::string path) const {
    std::ofstream out(path);
    out << to_string() << std::endl;
}

bool move_t::operator==(const move_t& other) const {
    return move[0] == other.move[0] &&
           move[1] == other.move[1] &&
           move[2] == other.move[2] &&
           move[3] == other.move[3];
}
