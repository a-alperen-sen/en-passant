
#include "../src/bitboard.h"
#include "../src/move.h"
#include "../src/position.h"
#include "../src/player.h"

#include <iostream>
#include <sstream>
#include <string>
#include <vector>

static bool starts_with(const std::string& s, const std::string& prefix) {
    return s.rfind(prefix, 0) == 0;
}

static move_t parse_uci_move(const std::string& s) {
    // Format: e2e4 or e7e8q
    // move_t coords: x = row (0..7 from top), y = file (0..7 from 'a')
    if (s.size() < 4) return move_t(0,0,0,0);

    char f1 = s[0], r1 = s[1], f2 = s[2], r2 = s[3];
    int y0 = f1 - 'a';
    int x0 = 8 - (r1 - '0');
    int y  = f2 - 'a';
    int x  = 8 - (r2 - '0');

    move_t m(x0, y0, x, y);

    if (s.size() >= 5) {
        m.is_promotion = true;
        m.promote_to = s[4];  // 'q', 'r', 'b', or 'n'
    }
    return m;
}

int main(int argc, char* argv[]) {
    // Initialize bitboard attack tables (must be called once at startup)
    init_attack_tables();

    std::vector<move_t> history;

    std::string line;
    while (std::getline(std::cin, line)) {
        if (line == "uci") {
            std::cout << "id name en-passant-bb\n";
            std::cout << "id author Adrien\n";
            std::cout << "uciok\n";
        }
        else if (line == "isready") {
            std::cout << "readyok\n";
        }
        else if (line == "ucinewgame") {
            history.clear();
        }
        else if (starts_with(line, "position")) {
            // We support: "position startpos moves ..."
            history.clear();

            std::istringstream iss(line);
            std::string token;
            iss >> token; // "position"
            iss >> token; // "startpos" or "fen"

            if (token == "startpos") {
                // optional: "moves"
                if (iss >> token) {
                    if (token == "moves") {
                        while (iss >> token) {
                            history.push_back(parse_uci_move(token));
                        }
                    }
                }
            } else if (token == "fen") {
                // Not implemented (lichess-bot usually uses startpos)
                // Consume until "moves" if present, apply moves only.
                std::string t;
                while (iss >> t) {
                    if (t == "moves") break;
                }
                while (iss >> t) {
                    history.push_back(parse_uci_move(t));
                }
            }
        }
        else if (starts_with(line, "go")) {
            // Build position from history
            position_t pos;
            pos.set_startpos();
            for (const auto& move : history) {
                pos.make_move(move);
            }

            // side to move is updated by position
            bool white_to_move = (pos.side_to_move == WHITE);
            player_t player = {white_to_move};

            std::vector<move_t> moves = player.get_moves(pos);
            if (moves.empty()) {
                std::cout << "bestmove 0000\n";
                continue;
            }

            move_t best = player.best_move(pos, history);
            std::cout << "bestmove " << best.to_string() << "\n";
        }
        else if (line == "quit") {
            break;
        }
        else if (starts_with(line, "setoption")) {
            // Ignore options for now
        }
        else if (line == "stop") {
            // Search is synchronous right now; ignore.
        }
    }

    return 0;
}
