#include "bitboard.h"
#include "move.h"
#include "position.h"
#include "player.h"

#include <fstream>
#include <vector>

std::vector<move_t> read_moves(std::string& path) {

    std::vector<move_t> history;
    std::ifstream file(path);
    std::string line;

    while (std::getline(file, line)) {
        int file1 = line[0] - 'a';
        int rank1 = '8' - line[1];
        int file2 = line[2] - 'a';
        int rank2 = '8' - line[3];
        move_t move(rank1, file1, rank2, file2);

        if (line.size() == 5) {
            move.is_promotion = true;
            move.promote_to = line[4];  // 'q', 'r', 'b', or 'n'
        }

        history.push_back(move);
    }
    return history;
}

int main(int argc, char* argv[]) {
    // Initialize bitboard attack tables (must be called once at startup)
    init_attack_tables();

    // Parse the arguments to get read and write path.
    std::string read_path;
    std::string write_path;

    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];

        if (arg == "-H") {
            if (i + 1 < argc) read_path = argv[++i];
        }
        if (arg == "-m") {
            if (i + 1 < argc) write_path = argv[++i];
        }
    }

    // Record the moves to history.
    std::vector<move_t> history = read_moves(read_path);

    // Initialize the position with the starting position
    position_t position;
    position.set_startpos();

    // Apply moves from history to the position
    for (const move_t& move : history) {
        position.make_move(move);
    }

    // side_to_move is updated by make_move
    bool is_white = (position.side_to_move == WHITE);
    player_t player = {is_white};

    // Heuristics go here. Traverse the moves to find the best one.
    move_t best_move = player.best_move(position, history);

    // Write the best move to the file passed as the second argument.
    best_move.play(write_path);

    // write_all_moves(read_path, write_path);

    // play_full_game(read_path, write_path);

    return 0;
}
