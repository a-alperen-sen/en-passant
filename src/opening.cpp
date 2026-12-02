#include "opening.h"
#include "move.h"

#include <stdlib.h>
#include <stdio.h>
#include <vector>
#include <string>
#include <cstdlib>

//constructor
opening_t::opening_t(std::string name, std::vector<std::string> moves)
        : name {name}, moves {moves}, is_disproved {false} {
            moves_mtype = to_move();
        }

//converts string "moves" to a vector of move_t
std::vector<move_t> opening_t::to_move(){
    std::vector<move_t> moves_conv;

    for (size_t i = 0; i < moves.size(); i++){
        int file1 = moves[i][0] - 'a';
        int rank1 = '8' - moves[i][1];
        int file2 = moves[i][2] - 'a';
        int rank2 = '8' - moves[i][3];
        move_t move(rank1, file1, rank2, file2);

        if (moves[i].size() == 5) {
            move.is_promotion = true;
            char promote_to = moves[i][4];
            if (promote_to == 'r') {
                move.promote_to = 'r';
            }
            else if (promote_to == 'k') {
                move.promote_to = 'n';
            }
            else if (promote_to == 'b') {
                move.promote_to = 'b';
            }
            else {
                move.promote_to = 'q';
            }
        }
        moves_conv.push_back(move);
    }
    return moves_conv;
}

//matches sequence with the history and generates next move if matches.
int opening_t::moves_match(const std::vector<move_t>& hist_moves){
    if (is_disproved == true){
        return -1;
    }

    if (hist_moves.size() == 0){
        return 0;
    }

    if (hist_moves.size() >= moves.size()){
        is_disproved = true;
        return -1;
    }

    for ( int i = 0; i < hist_moves.size(); i++){
        if (!(hist_moves[i] == moves_mtype[i])){
            is_disproved = true;
            return -1;
        }
    }
    return hist_moves.size();
}

openingBook_t::openingBook_t() {
    // Italian Game
    openings.push_back(opening_t("Italian Game", std::vector<std::string>{
        "e2e4", "e7e5", "g1f3", "b8c6", "f1c4", "f8c5", "c2c3",
        "g8f6", "d2d4", "e5d4", "c3d4", "c5b4", "c1d2", "b4d2",
        "b1d2", "d7d5", "e4d5", "f6d5"
    }));

    // Ruy Lopez
    openings.push_back(opening_t("Ruy Lopez", std::vector<std::string>{
        "e2e4", "e7e5", "g1f3", "b8c6", "f1b5", "a7a6", "b5a4",
        "g8f6", "e1g1", "f8e7", "f1e1", "b7b5", "a4b3", "d7d6",
        "c2c3", "e8g8", "h2h3", "c6a5", "b3c2", "c7c5", "d2d4",
        "d8c7"
    }));

    // Scotch Game
    openings.push_back(opening_t("Scotch Game", std::vector<std::string>{
        "e2e4", "e7e5", "g1f3", "b8c6", "d2d4", "e5d4", "f3d4",
        "g8f6", "d4c6", "b7c6", "e4e5", "d8e7", "d1e2", "f6d5",
        "c2c4"
    }));

    // Four Knights Game
    openings.push_back(opening_t("Four Knights Game", std::vector<std::string>{
        "e2e4", "e7e5", "g1f3", "b8c6", "b1c3", "g8f6", "f1b5",
        "f6d4", "b5a4", "f8c5", "f3e5", "e8g8", "e5c6", "d7c6",
        "a4c6", "d8e8", "c6a4", "d4c2", "e1g1", "c2a1"
    }));

    // King's Gambit
    openings.push_back(opening_t("King's Gambit", std::vector<std::string>{
        "e2e4", "e7e5", "f2f4", "e5f4", "g1f3", "g7g5", "h2h4",
        "g5g4", "f3e5", "g8f6", "d2d4", "d7d6", "e5c4", "f6e4",
        "c1f4"
    }));

    // Vienna Game
    openings.push_back(opening_t("Vienna Game", std::vector<std::string>{
        "e2e4", "e7e5", "b1c3", "g8f6", "f2f4", "d7d5", "f4e5",
        "f6e4", "g1f3", "f8e7", "d2d4", "e8g8"
    }));

    // Sicilian Defense Najdorf
    openings.push_back(opening_t("Sicilian Defense Najdorf", std::vector<std::string>{
        "e2e4", "c7c5", "g1f3", "d7d6", "d2d4", "c5d4", "f3d4",
        "g8f6", "b1c3", "a7a6", "f1e2", "e7e5", "d4b3", "f8e7",
        "e1g1", "e8g8", "f2f4", "b8c6"
    }));

    // Sicilian Defense Dragon
    openings.push_back(opening_t("Sicilian Defense Dragon", std::vector<std::string>{
        "e2e4", "c7c5", "g1f3", "d7d6", "d2d4", "c5d4", "f3d4",
        "g8f6", "b1c3", "g7g6", "c1e3", "f8g7", "f2f3", "e8g8",
        "d1d2", "b8c6"
    }));

    // French Defense
    openings.push_back(opening_t("French Defense", std::vector<std::string>{
        "e2e4", "e7e6", "d2d4", "d7d5", "e4e5", "c7c5", "c2c3",
        "b8c6", "g1f3", "d8b6", "f1e2", "c8d7"
    }));

    // Caro-Kann Defense
    openings.push_back(opening_t("Caro-Kann Defense", std::vector<std::string>{
        "e2e4", "c7c6", "d2d4", "d7d5", "e4d5", "c6d5", "f1d3",
        "b8c6", "c2c3", "g8f6", "c1f4"
    }));

    // Pirc Defense
    openings.push_back(opening_t("Pirc Defense", std::vector<std::string>{
        "e2e4", "d7d6", "d2d4", "g8f6", "b1c3", "g7g6", "f2f4",
        "f8g7", "g1f3", "e8g8", "f1d3"
    }));

    // Scandinavian Defense
    openings.push_back(opening_t("Scandinavian Defense", std::vector<std::string>{
        "e2e4", "d7d5", "e4d5", "d8d5", "b1c3", "d5a5", "d2d4",
        "g8f6", "g1f3", "c8g4"
    }));

    // Queen's Gambit Declined
    openings.push_back(opening_t("Queen's Gambit Declined", std::vector<std::string>{
        "d2d4", "d7d5", "c2c4", "e7e6", "b1c3", "g8f6", "c1g5",
        "f8e7", "e2e3", "e8g8", "g1f3", "b8d7", "a1c1", "c7c6",
        "c4d5"
    }));

    // Queen's Gambit Accepted
    openings.push_back(opening_t("Queen's Gambit Accepted", std::vector<std::string>{
        "d2d4", "d7d5", "c2c4", "d5c4", "e2e4", "b8c6", "f1e2",
        "e7e5", "d4e5", "d8d1", "e1d1", "c6e5"
    }));

    // Slav Defense
    openings.push_back(opening_t("Slav Defense", std::vector<std::string>{
        "d2d4", "d7d5", "c2c4", "c7c6", "g1f3", "g8f6", "b1c3",
        "d5c4", "a2a4", "f8g4", "e2e3"
    }));

    // King's Indian Defense
    openings.push_back(opening_t("King's Indian Defense", std::vector<std::string>{
        "d2d4", "g8f6", "c2c4", "g7g6", "b1c3", "f8g7", "e2e4",
        "d7d6", "f2f4", "e8g8", "g1f3"
    }));

    // Nimzo-Indian Defense
    openings.push_back(opening_t("Nimzo-Indian Defense", std::vector<std::string>{
        "d2d4", "g8f6", "c2c4", "e7e6", "b1c3", "f8b4", "d1c2",
        "d7d5", "c4d5", "e6d5", "c1g5", "h7h6", "g5h4", "c7c5"
    }));

    // Queen's Indian Defense
    openings.push_back(opening_t("Queen's Indian Defense", std::vector<std::string>{
        "d2d4", "g8f6", "c2c4", "e7e6", "g1f3", "b7b6", "a2a3",
        "c8b7", "b1c3", "d7d5", "c4d5", "f6d5"
    }));

    // English Opening (Symmetrical)
    openings.push_back(opening_t("English Opening (Symmetrical)", std::vector<std::string>{
        "c2c4", "c7c5", "b1c3", "b8c6", "g1f3", "g8f6", "d2d4",
        "c5d4", "f3d4", "e7e6", "g2g3"
    }));

    // Reti Opening
    openings.push_back(opening_t("Reti Opening", std::vector<std::string>{
        "g1f3", "d7d5", "c2c4", "d5c4", "d2d4", "g8f6", "d1a4",
        "b8c6", "e2e4"
    }));

    // Bird's Opening
    openings.push_back(opening_t("Bird's Opening", std::vector<std::string>{
        "f2f4", "d7d5", "g1f3", "g8f6", "e2e3", "g7g6", "b2b3",
        "f8g7", "c1b2"
    }));

    // Dutch Defense
    openings.push_back(opening_t("Dutch Defense", std::vector<std::string>{
        "d2d4", "f7f5", "g2g3", "g8f6", "f1g2", "g7g6", "g1f3",
        "f8g7", "e1g1", "e8g8"
    }));

    // Budapest Gambit
    openings.push_back(opening_t("Budapest Gambit", std::vector<std::string>{
        "d2d4", "g8f6", "c2c4", "e7e5", "d4e5", "f6g4", "f2f4",
        "d7d6", "e5d6", "f8d6"
    }));

    // Fried Liver Attack
    openings.push_back(opening_t("Fried Liver Attack", std::vector<std::string>{
        "e2e4", "e7e5", "g1f3", "b8c6", "f1c4", "g8f6", "f3g5",
        "d7d5", "e4d5", "f6d5", "g5f7", "e8f7", "d1f3", "f7e6",
        "f3e4"
    }));

    // Scholar's Mate
    openings.push_back(opening_t("Scholar's Mate", std::vector<std::string>{
        "e2e4", "e7e5", "d1h5", "b8c6", "f1c4", "g8f6", "h5f7"
    }));

    // Danish Gambit
    openings.push_back(opening_t("Danish Gambit", std::vector<std::string>{
        "e2e4", "e7e5", "d2d4", "e5d4", "c2c3", "d4c3", "f1c4",
        "c3b2", "c1b2"
    }));

    // Evans Gambit
    openings.push_back(opening_t("Evans Gambit", std::vector<std::string>{
            "e2e4", "e7e5", "g1f3", "b8c6", "f1c4", "f8c5", "b2b4",
            "c5b4", "c2c3", "b4a5", "d2d4"
        }));

    // Scotch Gambit
    openings.push_back(opening_t("Scotch Gambit", std::vector<std::string>{
        "e2e4", "e7e5", "g1f3", "b8c6", "d2d4", "e5d4", "f1c4",
        "f8c5", "e1g1", "d7d6", "c2c3"
    }));

    // Alekhine's Defense
    openings.push_back(opening_t("Alekhine's Defense", std::vector<std::string>{
        "e2e4", "g8f6", "e4e5", "f6d5", "d2d4", "d7d6", "g1f3",
        "c8g4", "f1e2", "e7e6", "e1g1", "f8e7"
    }));

    // Benoni Defense
    openings.push_back(opening_t("Benoni Defense", std::vector<std::string>{
        "d2d4", "g8f6", "c2c4", "c7c5", "d4d5", "e7e5", "b1c3",
        "d7d6", "e2e4", "f8e7", "g1f3", "e8g8"
    }));

    // Benko Gambit
    openings.push_back(opening_t("Benko Gambit", std::vector<std::string>{
        "d2d4", "g8f6", "c2c4", "c7c5", "d4d5", "b7b5", "c4b5",
        "a7a6", "b5a6", "c8a6"
    }));

    // Grünfeld Defense
    openings.push_back(opening_t("Grünfeld Defense", std::vector<std::string>{
        "d2d4", "g8f6", "c2c4", "g7g6", "b1c3", "d7d5", "c4d5",
        "f6d5", "e2e4", "d5c3", "b2c3", "f8g7"
    }));

    // Bogo-Indian Defense
    openings.push_back(opening_t("Bogo-Indian Defense", std::vector<std::string>{
        "d2d4", "g8f6", "c2c4", "e7e6", "g1f3", "f8b4", "c1d2",
        "d8e7", "a2a3", "b4d2"
    }));

    // Catalan Opening
    openings.push_back(opening_t("Catalan Opening", std::vector<std::string>{
        "d2d4", "g8f6", "c2c4", "e7e6", "g2g3", "d7d5", "f1g2",
        "f8e7", "g1f3", "e8g8", "e1g1"
    }));

    // Trompowsky Attack
    openings.push_back(opening_t("Trompowsky Attack", std::vector<std::string>{
        "d2d4", "g8f6", "c1g5", "e7e6", "e2e4", "h7h6", "g5f6",
        "d8f6", "b1c3", "f8b4"
    }));

    // London System
    openings.push_back(opening_t("London System", std::vector<std::string>{
        "d2d4", "d7d5", "g1f3", "g8f6", "c1f4", "c7c5", "e2e3",
        "b8c6", "c2c3", "d8b6"
    }));

    // Colle System
    openings.push_back(opening_t("Colle System", std::vector<std::string>{
        "d2d4", "d7d5", "g1f3", "g8f6", "e2e3", "e7e6", "f1d3",
        "c7c5", "b1d2", "b8c6"
    }));

    // Torre Attack
    openings.push_back(opening_t("Torre Attack", std::vector<std::string>{
        "d2d4", "g8f6", "g1f3", "e7e6", "c1g5", "f8e7", "e2e3",
        "e8g8", "f1d3"
    }));

    // Vienna Gambit
    openings.push_back(opening_t("Vienna Gambit", std::vector<std::string>{
        "e2e4", "e7e5", "b1c3", "g8f6", "f2f4", "e5f4", "g1f3",
        "d7d5", "e4d5", "f6d5", "c3d5", "d8d5"
    }));

    // Bishop's Opening
    openings.push_back(opening_t("Bishop's Opening", std::vector<std::string>{
        "e2e4", "e7e5", "f1c4", "g8f6", "d2d3", "c7c6", "b1c3",
        "f8c5", "g1f3", "d7d6"
    }));

    // Center Game
    openings.push_back(opening_t("Center Game", std::vector<std::string>{
        "e2e4", "e7e5", "d2d4", "e5d4", "d1d4", "b8c6", "d4e3",
        "g8f6", "b1c3", "f8b4"
    }));

    // Portuguese Opening
    openings.push_back(opening_t("Portuguese Opening", std::vector<std::string>{
        "e2e4", "e7e5", "f1b5", "g8f6", "e1g1", "f6e4", "d2d4",
        "e4d6", "b5c6", "d7c6", "d4e5", "d6f5"
    }));

    // Elephant Gambit
    openings.push_back(opening_t("Elephant Gambit", std::vector<std::string>{
        "e2e4", "e7e5", "g1f3", "d7d5", "e4d5", "f8d6", "d2d4",
        "e5e4", "f3e5", "g8f6"
    }));

    // Latvian Gambit
    openings.push_back(opening_t("Latvian Gambit", std::vector<std::string>{
        "e2e4", "e7e5", "g1f3", "f7f5", "f3e5", "d8f6", "e5c4",
        "f5e4", "d2d3"
    }));

    // Philidor Defense
    openings.push_back(opening_t("Philidor Defense", std::vector<std::string>{
        "e2e4", "e7e5", "g1f3", "d7d6", "d2d4", "e5d4", "d1d4",
        "b8c6", "d4d1", "c8g4", "f1e2"
    }));

    // Czech Defense
    openings.push_back(opening_t("Czech Defense", std::vector<std::string>{
        "e2e4", "d7d6", "d2d4", "g8f6", "b1c3", "c7c6", "f2f4",
        "d8a5", "f1d3", "e7e5"
    }));

    // Owen's Defense
    openings.push_back(opening_t("Owen's Defense", std::vector<std::string>{
        "e2e4", "b7b6", "d2d4", "c8b7", "b1c3", "e7e6", "g1f3",
        "f8b4"
    }));

    // Modern Defense
    openings.push_back(opening_t("Modern Defense", std::vector<std::string>{
        "e2e4", "g7g6", "d2d4", "f8g7", "b1c3", "d7d6", "f2f4",
        "b8c6", "g1f3"
    }));

    // Alapin Sicilian
    openings.push_back(opening_t("Alapin Sicilian", std::vector<std::string>{
        "e2e4", "c7c5", "c2c3", "d7d5", "e4d5", "d8d5", "d2d4",
        "g8f6", "g1f3", "c8g4"
    }));

    // Closed Sicilian
    openings.push_back(opening_t("Closed Sicilian", std::vector<std::string>{
        "e2e4", "c7c5", "b1c3", "b8c6", "g2g3", "g7g6", "f1g2",
        "f8g7", "d2d3", "d7d6"
    }));

    // Sveshnikov Sicilian
    openings.push_back(opening_t("Sveshnikov Sicilian", std::vector<std::string>{
        "e2e4", "c7c5", "g1f3", "b8c6", "d2d4", "c5d4", "f3d4",
        "g8f6", "b1c3", "e7e5", "d4b5", "d7d6"
    }));

    // Accelerated Dragon
    openings.push_back(opening_t("Accelerated Dragon", std::vector<std::string>{
        "e2e4", "c7c5", "g1f3", "b8c6", "d2d4", "c5d4", "f3d4",
        "g7g6", "b1c3", "f8g7", "c1e3", "g8f6"
    }));

    // French Advance Variation
    openings.push_back(opening_t("French Advance", std::vector<std::string>{
        "e2e4", "e7e6", "d2d4", "d7d5", "e4e5", "c7c5", "c2c3",
        "b8c6", "g1f3", "d8b6"
    }));

    // French Winawer
    openings.push_back(opening_t("French Winawer", std::vector<std::string>{
        "e2e4", "e7e6", "d2d4", "d7d5", "b1c3", "f8b4", "e4e5",
        "c7c5", "a2a3", "b4c3", "b2c3", "d8c7"
    }));

    // Caro-Kann Advance
    openings.push_back(opening_t("Caro-Kann Advance", std::vector<std::string>{
        "e2e4", "c7c6", "d2d4", "d7d5", "e4e5", "c8f5", "f1e2",
        "e7e6", "g1f3"
    }));

    // Caro-Kann Panov Attack
    openings.push_back(opening_t("Caro-Kann Panov", std::vector<std::string>{
        "e2e4", "c7c6", "d2d4", "d7d5", "e4d5", "c6d5", "c2c4",
        "g8f6", "b1c3", "b8c6", "g1f3"
    }));

    // Pirc Austrian Attack
    openings.push_back(opening_t("Pirc Austrian Attack", std::vector<std::string>{
        "e2e4", "d7d6", "d2d4", "g8f6", "b1c3", "g7g6", "f2f4",
        "f8g7", "g1f3", "e8g8", "f1d3"
    }));

    // Scandinavian Portuguese
    openings.push_back(opening_t("Scandinavian Portuguese", std::vector<std::string>{
        "e2e4", "d7d5", "e4d5", "g8f6", "d2d4", "f6d5", "g1f3",
        "c8g4", "f1e2", "c7c6"
    }));
    
    // King's Indian Attack
    openings.push_back(opening_t("King's Indian Attack", std::vector<std::string>{
        "g1f3", "d7d5", "g2g3", "g8f6", "f1g2", "c7c5", "e1g1",
        "b8c6", "d2d3", "e7e6", "b1d2", "f8e7"
    }));

    // Hippopotamus Defense
    openings.push_back(opening_t("Hippopotamus Defense", std::vector<std::string>{
        "e2e4", "g7g6", "d2d4", "f8g7", "b1c3", "d7d6", "g1f3",
        "e7e6", "f1e2", "b8d7", "e1g1", "b7b6"
    }));

    // Orangutan Opening
    openings.push_back(opening_t("Orangutan Opening", std::vector<std::string>{
        "b2b4", "e7e5", "c1b2", "f8b4", "b1c3", "g8f6", "e2e3",
        "e8g8", "g1f3", "d7d5"
    }));

    // Polish Opening
    openings.push_back(opening_t("Polish Opening", std::vector<std::string>{
        "b2b4", "e7e5", "c1b2", "f8b4", "b1c3", "b4c3", "b2c3",
        "g8f6", "e2e4", "e8g8"
    }));

    // Grob's Attack
    openings.push_back(opening_t("Grob's Attack", std::vector<std::string>{
        "g2g4", "d7d5", "f1g2", "c8g4", "c2c4", "d5c4", "d1a4",
        "b8c6", "d2d4"
    }));

    // Dunst Opening
    openings.push_back(opening_t("Dunst Opening", std::vector<std::string>{
        "b1c3", "d7d5", "e2e4", "d5e4", "c3e4", "g8f6", "e4f6",
        "d8f6", "d2d4", "c7c5"
    }));

    // Sodium Attack
    openings.push_back(opening_t("Sodium Attack", std::vector<std::string>{
        "b1c3", "d7d5", "e2e4", "d5e4", "c3e4", "g8f6", "d2d3",
        "f6e4", "d3e4", "c7c5"
    }));

    // Van't Kruijs Opening
    openings.push_back(opening_t("Van't Kruijs Opening", std::vector<std::string>{
        "e2e3", "e7e5", "d2d4", "e5d4", "e3d4", "d7d5", "g1f3",
        "g8f6", "f1d3", "f8d6"
    }));

    // Barnes Opening
    openings.push_back(opening_t("Barnes Opening", std::vector<std::string>{
        "f2f3", "e7e5", "e2e4", "f8c5", "g1h3", "d7d6", "b1c3",
        "g8f6"
    }));

    // Clemenz Opening
    openings.push_back(opening_t("Clemenz Opening", std::vector<std::string>{
        "h2h3", "d7d5", "d2d4", "g8f6", "g1f3", "c7c5", "c2c4",
        "e7e6"
    }));

    // Amar Opening
    openings.push_back(opening_t("Amar Opening", std::vector<std::string>{
        "g1h3", "d7d5", "g2g3", "e7e5", "f1g2", "g8f6", "d2d3",
        "f8c5"
    }));

    // Crab Opening
    openings.push_back(opening_t("Crab Opening", std::vector<std::string>{
        "a2a3", "e7e5", "e2e3", "d7d5", "d2d4", "e5d4", "e3d4",
        "g8f6", "g1f3", "f8d6"
    }));

    // Anderssen's Opening
    openings.push_back(opening_t("Anderssen's Opening", std::vector<std::string>{
        "a2a3", "e7e5", "e2e4", "g8f6", "b1c3", "f8c5", "g1f3",
        "d7d6"
    }));

    // Ware Opening
    openings.push_back(opening_t("Ware Opening", std::vector<std::string>{
        "a2a4", "e7e5", "e2e4", "g8f6", "b1c3", "f8b4", "g1f3",
        "d7d6"
    }));

    // Durkin's Attack
    openings.push_back(opening_t("Durkin's Attack", std::vector<std::string>{
        "b1a3", "d7d5", "d2d4", "g8f6", "g1f3", "c8f5", "c2c4",
        "e7e6"
    }));

    // Nimzowitsch-Larsen Attack
    openings.push_back(opening_t("Nimzowitsch-Larsen Attack", std::vector<std::string>{
        "b2b3", "e7e5", "c1b2", "b8c6", "e2e3", "g8f6", "g1f3",
        "d7d5", "f1b5"
    }));

    // Sokolsky Opening
    openings.push_back(opening_t("Sokolsky Opening", std::vector<std::string>{
        "b2b4", "d7d5", "c1b2", "c8g4", "b4b5", "g4d1", "b2g7",
        "d1c2", "g7h8"
    }));

    // Konstantinopolsky Opening
    openings.push_back(opening_t("Konstantinopolsky Opening", std::vector<std::string>{
        "g1f3", "g7g6", "e2e4", "f8g7", "d2d4", "d7d6", "f1e2",
        "g8f6", "b1c3", "e8g8"
    }));

    // Anti-Benoni
    openings.push_back(opening_t("Anti-Benoni", std::vector<std::string>{
        "d2d4", "g8f6", "c2c4", "c7c5", "d4d5", "e7e5", "b1c3",
        "d7d6", "e2e4", "f8e7", "g1f3", "e8g8"
    }));

    // Blumenfeld Gambit
    openings.push_back(opening_t("Blumenfeld Gambit", std::vector<std::string>{
        "d2d4", "g8f6", "c2c4", "e7e6", "g1f3", "c7c5", "d4d5",
        "b7b5", "d5e6", "f7e6", "c4b5", "d7d5"
    }));

    // Old Benoni
    openings.push_back(opening_t("Old Benoni", std::vector<std::string>{
        "d2d4", "c7c5", "d4d5", "e7e5", "b1c3", "d7d6", "e2e4",
        "g8f6", "g1f3", "f8e7"
    }));

    // Catalan Closed
    openings.push_back(opening_t("Catalan Closed", std::vector<std::string>{
        "d2d4", "g8f6", "c2c4", "e7e6", "g2g3", "d7d5", "f1g2",
        "f8e7", "g1f3", "e8g8", "e1g1", "b8d7"
    }));

    // Catalan Open
    openings.push_back(opening_t("Catalan Open", std::vector<std::string>{
        "d2d4", "g8f6", "c2c4", "e7e6", "g2g3", "d7d5", "f1g2",
        "d5c4", "d1c2", "a7a6", "d1c4", "b7b5"
    }));

    // Neo-Grünfeld
    openings.push_back(opening_t("Neo-Grünfeld", std::vector<std::string>{
        "d2d4", "g8f6", "c2c4", "g7g6", "g1f3", "f8g7", "g2g3",
        "c7c6", "f1g2", "d7d5"
    }));

    // Leningrad Dutch
    openings.push_back(opening_t("Leningrad Dutch", std::vector<std::string>{
        "d2d4", "f7f5", "g2g3", "g8f6", "f1g2", "g7g6", "g1f3",
        "f8g7", "e1g1", "e8g8", "c2c4", "d7d6"
    }));

    // Stonewall Dutch
    openings.push_back(opening_t("Stonewall Dutch", std::vector<std::string>{
        "d2d4", "f7f5", "g2g3", "g8f6", "f1g2", "e7e6", "g1f3",
        "d7d5", "e1g1", "f8e7", "c2c4", "c7c6"
    }));

    // Classical Dutch
    openings.push_back(opening_t("Classical Dutch", std::vector<std::string>{
        "d2d4", "f7f5", "c2c4", "g8f6", "g1f3", "e7e6", "g2g3",
        "f8e7", "f1g2", "e8g8", "e1g1", "d7d6"
    }));

    // Blackmar-Diemer Gambit
    openings.push_back(opening_t("Blackmar-Diemer Gambit", std::vector<std::string>{
        "d2d4", "d7d5", "e2e4", "d5e4", "b1c3", "g8f6", "f2f3",
        "e4f3", "g1f3", "c7c6"
    }));

    // Halosar Trap
    openings.push_back(opening_t("Halosar Trap", std::vector<std::string>{
        "d2d4", "g8f6", "c2c4", "e7e6", "b1c3", "f8b4", "d1c2",
        "d7d5", "c4d5", "d8d5", "c1d2", "b4c3"
    }));

    // Queen's Pawn Game
    openings.push_back(opening_t("Queen's Pawn Game", std::vector<std::string>{
        "d2d4", "d7d5", "g1f3", "g8f6", "c1f4", "c7c6", "e2e3",
        "c8f5", "c2c4", "e7e6"
    }));

    // Veresov Attack
    openings.push_back(opening_t("Veresov Attack", std::vector<std::string>{
        "d2d4", "g8f6", "b1c3", "d7d5", "c1g5", "b8d7", "f2f3",
        "c7c6", "d1d2"
    }));

    // Barry Attack
    openings.push_back(opening_t("Barry Attack", std::vector<std::string>{
        "d2d4", "g8f6", "g1f3", "g7g6", "b1c3", "d7d5", "c1f4",
        "f8g7", "e2e3", "e8g8"
    }));

    // Richter-Veresov Attack
    openings.push_back(opening_t("Richter-Veresov Attack", std::vector<std::string>{
        "d2d4", "g8f6", "b1c3", "d7d5", "c1g5", "b8d7", "f2f3",
        "c7c5", "d4c5", "d8a5"
    }));

    // Old Indian Defense
    openings.push_back(opening_t("Old Indian Defense", std::vector<std::string>{
        "d2d4", "g8f6", "c2c4", "d7d6", "b1c3", "e7e5", "g1f3",
        "b8d7", "e2e4", "f8e7"
    }));

    // Modern Benoni
    openings.push_back(opening_t("Modern Benoni", std::vector<std::string>{
        "d2d4", "g8f6", "c2c4", "c7c5", "d4d5", "e7e6", "b1c3",
        "e6d5", "c4d5", "d7d6", "e2e4", "g7g6"
    }));

    // Accelerated Fianchetto
    openings.push_back(opening_t("Accelerated Fianchetto", std::vector<std::string>{
        "g2g3", "d7d5", "f1g2", "g8f6", "g1f3", "c7c6", "d2d4",
        "c8g4", "e1g1", "b8d7"
    }));

    // King's Fianchetto
    openings.push_back(opening_t("King's Fianchetto", std::vector<std::string>{
        "g2g3", "e7e5", "f1g2", "d7d5", "g1f3", "b8c6", "d2d4",
        "e5d4", "f3d4", "c8g4"
    }));

    // Queen's Fianchetto
    openings.push_back(opening_t("Queen's Fianchetto", std::vector<std::string>{
        "g2g3", "d7d5", "f1g2", "c7c5", "g1f3", "b8c6", "e1g1",
        "g8f6", "d2d4", "c5d4"
    }));
    }
    std::vector<move_t> openingBook_t::available_opening_moves(const std::vector<move_t> &history){

        std::vector<move_t> available_openings = {};

        for(auto& opening : openings){
            int next_move_ind = opening.moves_match(history);

            if (next_move_ind != -1){
               available_openings.push_back(opening.moves_mtype[next_move_ind]);
            }
    }

    return available_openings;
}
