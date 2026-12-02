#include "player.h"
#include "move.h"
#include "position.h"
#include "bitboard.h"
#include "opening.h"

#include <chrono>
#include <algorithm>
#include <random>
#include <cstdlib>

// Constants for alpha-beta (must be safely negatable, so avoid INT_MIN/INT_MAX)
static constexpr int INF = 1000000;
static constexpr int MATE = 1000000;

// Piece values for evaluation
static const int PIECE_VALUES[PIECE_TYPE_NB] = {
    100,   // PAWN
    320,   // KNIGHT
    330,   // BISHOP
    500,   // ROOK
    900,   // QUEEN
    20000  // KING
};

// Piece-Square Tables (from white's perspective, rank 0 = rank 1)
// Pawn PST - encourages central control and advancement
static const int PAWN_PST[64] = {
      0,  0,  0,  0,  0,  0,  0,  0,   // Rank 1 (never occupied)
     50, 50, 50, 50, 50, 50, 50, 50,   // Rank 2 (about to promote)
     10, 10, 20, 30, 30, 20, 10, 10,   // Rank 3
      5,  5, 10, 25, 25, 10,  5,  5,   // Rank 4
      0,  0,  0, 20, 20,  0,  0,  0,   // Rank 5
      5, -5,-10,  0,  0,-10, -5,  5,   // Rank 6
      5, 10, 10,-20,-20, 10, 10,  5,   // Rank 7 (starting position)
      0,  0,  0,  0,  0,  0,  0,  0    // Rank 8 (never occupied)
};

// Knight PST - prefers center, avoids edges
static const int KNIGHT_PST[64] = {
    -50,-40,-30,-30,-30,-30,-40,-50,
    -40,-20,  0,  0,  0,  0,-20,-40,
    -30,  0, 10, 15, 15, 10,  0,-30,
    -30,  5, 15, 20, 20, 15,  5,-30,
    -30,  0, 15, 20, 20, 15,  0,-30,
    -30,  5, 10, 15, 15, 10,  5,-30,
    -40,-20,  0,  5,  5,  0,-20,-40,
    -50,-40,-30,-30,-30,-30,-40,-50
};

// Bishop PST - prefers center and long diagonals
static const int BISHOP_PST[64] = {
    -20,-10,-10,-10,-10,-10,-10,-20,
    -10,  0,  0,  0,  0,  0,  0,-10,
    -10,  0,  5, 10, 10,  5,  0,-10,
    -10,  5,  5, 10, 10,  5,  5,-10,
    -10,  0, 10, 10, 10, 10,  0,-10,
    -10, 10, 10, 10, 10, 10, 10,-10,
    -10,  5,  0,  0,  0,  0,  5,-10,
    -20,-10,-10,-10,-10,-10,-10,-20
};

// Rook PST - prefers 7th rank and central files
static const int ROOK_PST[64] = {
      0,  0,  0,  0,  0,  0,  0,  0,
      5, 10, 10, 10, 10, 10, 10,  5,
     -5,  0,  0,  0,  0,  0,  0, -5,
     -5,  0,  0,  0,  0,  0,  0, -5,
     -5,  0,  0,  0,  0,  0,  0, -5,
     -5,  0,  0,  0,  0,  0,  0, -5,
     -5,  0,  0,  0,  0,  0,  0, -5,
      0,  0,  0,  5,  5,  0,  0,  0
};

// Queen PST - slight center preference
static const int QUEEN_PST[64] = {
    -20,-10,-10, -5, -5,-10,-10,-20,
    -10,  0,  0,  0,  0,  0,  0,-10,
    -10,  0,  5,  5,  5,  5,  0,-10,
     -5,  0,  5,  5,  5,  5,  0, -5,
      0,  0,  5,  5,  5,  5,  0, -5,
    -10,  5,  5,  5,  5,  5,  0,-10,
    -10,  0,  5,  0,  0,  0,  0,-10,
    -20,-10,-10, -5, -5,-10,-10,-20
};

// King PST (middlegame) - prefers safety (castled position)
static const int KING_PST_MG[64] = {
    -30,-40,-40,-50,-50,-40,-40,-30,
    -30,-40,-40,-50,-50,-40,-40,-30,
    -30,-40,-40,-50,-50,-40,-40,-30,
    -30,-40,-40,-50,-50,-40,-40,-30,
    -20,-30,-30,-40,-40,-30,-30,-20,
    -10,-20,-20,-20,-20,-20,-20,-10,
     20, 20,  0,  0,  0,  0, 20, 20,
     20, 30, 10,  0,  0, 10, 30, 20
};

// King PST (endgame) - prefers center
static const int KING_PST_EG[64] = {
    -20,-10,-10,-10,-10,-10,-10,-20,
    -10,  0,  0,  0,  0,  0,  0,-10,
    -10,  0, 10, 10, 10, 10,  0,-10,
    -10,  0, 10, 20, 20, 10,  0,-10,
    -10,  0, 10, 20, 20, 10,  0,-10,
    -10,  0, 10, 10, 10, 10,  0,-10,
    -10,  0,  0,  0,  0,  0,  0,-10,
    -20,-10,-10,-10,-10,-10,-10,-20
};

// File masks for pawn structure evaluation
static const bitboard_t FILE_MASKS[8] = {
    FILE_A, FILE_B, FILE_C, FILE_D, FILE_E, FILE_F, FILE_G, FILE_H
};

// Adjacent file masks for isolated pawn detection
static const bitboard_t ADJACENT_FILES[8] = {
    FILE_B,                 // A-file: only B adjacent
    FILE_A | FILE_C,        // B-file
    FILE_B | FILE_D,        // C-file
    FILE_C | FILE_E,        // D-file
    FILE_D | FILE_F,        // E-file
    FILE_E | FILE_G,        // F-file
    FILE_F | FILE_H,        // G-file
    FILE_G                  // H-file: only G adjacent
};

// Helper to convert position square to move coordinates
// Square uses: rank=0 is rank 1 (bottom), file=0 is file a
// move_t uses: x=0 is rank 8 (top), y=0 is file a
static void square_to_move_coord(int sq, int& x, int& y) {
    int rank = square_rank(sq);
    int file = square_file(sq);
    x = 7 - rank;  // Invert: rank 7 -> x=0, rank 0 -> x=7
    y = file;
}

// Generate all pseudo-legal moves for a position
std::vector<move_t> player_t::get_moves(const position_t& pos) const {
    std::vector<move_t> moves;
    Color us = is_white ? WHITE : BLACK;
    Color them = ~us;

    bitboard_t our_pieces = pos.occupied[us];
    bitboard_t their_pieces = pos.occupied[them];
    bitboard_t all_pieces = pos.occupied_all;
    bitboard_t empty = ~all_pieces;

    // Pawn moves
    bitboard_t pawns = pos.pieces[us][PAWN];
    while (pawns) {
        int from_sq = pop_lsb(pawns);
        int from_x, from_y;
        square_to_move_coord(from_sq, from_x, from_y);

        // Single push
        int push_sq = us == WHITE ? from_sq + 8 : from_sq - 8;
        if (push_sq >= 0 && push_sq < 64 && (empty & square_bb(push_sq))) {
            int to_x, to_y;
            square_to_move_coord(push_sq, to_x, to_y);
            move_t m(from_x, from_y, to_x, to_y);
            if ((us == WHITE && square_rank(push_sq) == 7) ||
                (us == BLACK && square_rank(push_sq) == 0)) {
                m.is_promotion = true;
            }
            moves.push_back(m);

            // Double push from starting rank
            int start_rank = us == WHITE ? 1 : 6;
            if (square_rank(from_sq) == start_rank) {
                int double_push_sq = us == WHITE ? from_sq + 16 : from_sq - 16;
                if (empty & square_bb(double_push_sq)) {
                    square_to_move_coord(double_push_sq, to_x, to_y);
                    moves.push_back(move_t(from_x, from_y, to_x, to_y));
                }
            }
        }

        // Captures
        bitboard_t attacks = PAWN_ATTACKS[us][from_sq] & (their_pieces | (pos.en_passant_sq != NO_SQUARE ? square_bb(pos.en_passant_sq) : 0));
        while (attacks) {
            int to_sq = pop_lsb(attacks);
            int to_x, to_y;
            square_to_move_coord(to_sq, to_x, to_y);
            move_t m(from_x, from_y, to_x, to_y);
            if ((us == WHITE && square_rank(to_sq) == 7) ||
                (us == BLACK && square_rank(to_sq) == 0)) {
                m.is_promotion = true;
            }
            moves.push_back(m);
        }
    }

    // Knight moves
    bitboard_t knights = pos.pieces[us][KNIGHT];
    while (knights) {
        int from_sq = pop_lsb(knights);
        int from_x, from_y;
        square_to_move_coord(from_sq, from_x, from_y);

        bitboard_t attacks = KNIGHT_ATTACKS[from_sq] & ~our_pieces;
        while (attacks) {
            int to_sq = pop_lsb(attacks);
            int to_x, to_y;
            square_to_move_coord(to_sq, to_x, to_y);
            moves.push_back(move_t(from_x, from_y, to_x, to_y));
        }
    }

    // Bishop moves
    bitboard_t bishops = pos.pieces[us][BISHOP];
    while (bishops) {
        int from_sq = pop_lsb(bishops);
        int from_x, from_y;
        square_to_move_coord(from_sq, from_x, from_y);

        bitboard_t attacks = bishop_attacks(from_sq, all_pieces) & ~our_pieces;
        while (attacks) {
            int to_sq = pop_lsb(attacks);
            int to_x, to_y;
            square_to_move_coord(to_sq, to_x, to_y);
            moves.push_back(move_t(from_x, from_y, to_x, to_y));
        }
    }

    // Rook moves
    bitboard_t rooks = pos.pieces[us][ROOK];
    while (rooks) {
        int from_sq = pop_lsb(rooks);
        int from_x, from_y;
        square_to_move_coord(from_sq, from_x, from_y);

        bitboard_t attacks = rook_attacks(from_sq, all_pieces) & ~our_pieces;
        while (attacks) {
            int to_sq = pop_lsb(attacks);
            int to_x, to_y;
            square_to_move_coord(to_sq, to_x, to_y);
            moves.push_back(move_t(from_x, from_y, to_x, to_y));
        }
    }

    // Queen moves
    bitboard_t queens = pos.pieces[us][QUEEN];
    while (queens) {
        int from_sq = pop_lsb(queens);
        int from_x, from_y;
        square_to_move_coord(from_sq, from_x, from_y);

        bitboard_t attacks = queen_attacks(from_sq, all_pieces) & ~our_pieces;
        while (attacks) {
            int to_sq = pop_lsb(attacks);
            int to_x, to_y;
            square_to_move_coord(to_sq, to_x, to_y);
            moves.push_back(move_t(from_x, from_y, to_x, to_y));
        }
    }

    // King moves
    int king_sq = pos.king_square(us);
    int king_x, king_y;
    square_to_move_coord(king_sq, king_x, king_y);

    bitboard_t king_attacks = KING_ATTACKS[king_sq] & ~our_pieces;
    while (king_attacks) {
        int to_sq = pop_lsb(king_attacks);
        int to_x, to_y;
        square_to_move_coord(to_sq, to_x, to_y);
        moves.push_back(move_t(king_x, king_y, to_x, to_y));
    }

    // Castling
    if (us == WHITE) {
        if ((pos.castling & WHITE_OO) && !(all_pieces & (square_bb(F1) | square_bb(G1)))) {
            if (!pos.is_attacked(E1, BLACK) && !pos.is_attacked(F1, BLACK) && !pos.is_attacked(G1, BLACK)) {
                moves.push_back(move_t(king_x, king_y, king_x, king_y + 2));
            }
        }
        if ((pos.castling & WHITE_OOO) && !(all_pieces & (square_bb(B1) | square_bb(C1) | square_bb(D1)))) {
            if (!pos.is_attacked(E1, BLACK) && !pos.is_attacked(D1, BLACK) && !pos.is_attacked(C1, BLACK)) {
                moves.push_back(move_t(king_x, king_y, king_x, king_y - 2));
            }
        }
    } else {
        if ((pos.castling & BLACK_OO) && !(all_pieces & (square_bb(F8) | square_bb(G8)))) {
            if (!pos.is_attacked(E8, WHITE) && !pos.is_attacked(F8, WHITE) && !pos.is_attacked(G8, WHITE)) {
                moves.push_back(move_t(king_x, king_y, king_x, king_y + 2));
            }
        }
        if ((pos.castling & BLACK_OOO) && !(all_pieces & (square_bb(B8) | square_bb(C8) | square_bb(D8)))) {
            if (!pos.is_attacked(E8, WHITE) && !pos.is_attacked(D8, WHITE) && !pos.is_attacked(C8, WHITE)) {
                moves.push_back(move_t(king_x, king_y, king_x, king_y - 2));
            }
        }
    }

    // Filter out illegal moves (moves that leave king in check)
    std::vector<move_t> legal_moves;
    for (const auto& move : moves) {
        position_t temp = pos;
        temp.make_move(move);
        if (!temp.is_attacked(temp.king_square(us), them)) {
            legal_moves.push_back(move);
        }
    }

    return legal_moves;
}

// Order moves for better alpha-beta pruning
void player_t::order_moves(std::vector<move_t>& moves, const position_t& pos, int ply) const {

    for (auto& move : moves) {
        float score = 0.0f;

        // Convert move coords to squares
        int from_sq = make_square(move.move[1], 7 - move.move[0]);
        int to_sq = make_square(move.move[3], 7 - move.move[2]);

        // Check if capture
        if (!pos.is_empty(to_sq)) {
            PieceType captured = pos.piece_on(to_sq);
            PieceType attacker = pos.piece_on(from_sq);
            if (captured != NO_PIECE_TYPE && attacker != NO_PIECE_TYPE) {
                // MVV-LVA ordering
                score = PIECE_VALUES[captured] - PIECE_VALUES[attacker] / 10.0f;
            }
        } else {
            // Quiet move - check killer moves
            if (ply < MAX_PLY) {
                if (move == killers[ply][0]) {
                    score = 90.0f;  // First killer
                } else if (move == killers[ply][1]) {
                    score = 80.0f;  // Second killer
                }
            }

            // Castling bonus - king moving 2 squares
            PieceType moving = pos.piece_on(from_sq);
            if (moving == KING && std::abs(move.move[3] - move.move[1]) == 2) {
                score = 500.0f;  // Castling - very high priority, below captures but above all other quiet moves
            }
        }

        int color_idx = is_white ? 0 : 1;
        score += history[color_idx][from_sq][to_sq] * 0.01f;

        // Promotions are valuable
        if (move.is_promotion) {
            score += 800.0f;
        }

        move.value = score;
    }

    std::sort(moves.begin(), moves.end(), [](const move_t& a, const move_t& b) {
        return a.value > b.value;
    });
}

// Store a killer move at the given ply
void player_t::store_killer(const move_t& move, int ply) {
    if (ply >= MAX_PLY) return;

    // Don't store if it's already the first killer
    if (move == killers[ply][0]) return;

    // Shift first killer to second slot, store new killer in first
    killers[ply][1] = killers[ply][0];
    killers[ply][0] = move;
}

// Zobrist hashing initialization
std::array<std::array<std::array<uint64_t, PIECE_TYPE_NB>, 64>, COLOR_NB> player_t::zobrist_pieces{};
uint64_t player_t::zobrist_side_to_move = 0;
uint64_t player_t::zobrist_castling[16] = {};
uint64_t player_t::zobrist_en_passant[8] = {};
bool player_t::zobrist_initialized = false;

void player_t::zobrist_init() {
    if (zobrist_initialized) return;

    std::mt19937_64 rng(2026);
    std::uniform_int_distribution<uint64_t> unif;

    for (int c = 0; c < COLOR_NB; c++) {
        for (int sq = 0; sq < 64; sq++) {
            for (int pt = 0; pt < PIECE_TYPE_NB; pt++) {
                zobrist_pieces[c][sq][pt] = unif(rng);
            }
        }
    }

    zobrist_side_to_move = unif(rng);

    for (int i = 0; i < 16; i++) {
        zobrist_castling[i] = unif(rng);
    }

    for (int i = 0; i < 8; i++) {
        zobrist_en_passant[i] = unif(rng);
    }

    zobrist_initialized = true;
}

uint64_t player_t::position_key_compute(const position_t& pos) const {
    uint64_t key = 0;

    for (int c = 0; c < COLOR_NB; c++) {
        for (int pt = 0; pt < PIECE_TYPE_NB; pt++) {
            bitboard_t bb = pos.pieces[c][pt];
            while (bb) {
                int sq = pop_lsb(bb);
                key ^= zobrist_pieces[c][sq][pt];
            }
        }
    }

    if (pos.side_to_move == BLACK) {
        key ^= zobrist_side_to_move;
    }

    key ^= zobrist_castling[pos.castling];

    if (pos.en_passant_sq != NO_SQUARE) {
        key ^= zobrist_en_passant[square_file(pos.en_passant_sq)];
    }

    return key;
}

// Compute game phase for tapered evaluation (0 = endgame, 24 = opening)
static int compute_phase(const position_t& pos) {
    int phase = 0;
    phase += popcount(pos.pieces[WHITE][KNIGHT] | pos.pieces[BLACK][KNIGHT]) * 1;
    phase += popcount(pos.pieces[WHITE][BISHOP] | pos.pieces[BLACK][BISHOP]) * 1;
    phase += popcount(pos.pieces[WHITE][ROOK] | pos.pieces[BLACK][ROOK]) * 2;
    phase += popcount(pos.pieces[WHITE][QUEEN] | pos.pieces[BLACK][QUEEN]) * 4;
    return phase;
}

// Check if a pawn is passed (no enemy pawns blocking or on adjacent files ahead)
static bool is_passed_pawn(const position_t& pos, int sq, Color us) {
    int file = square_file(sq);
    int rank = square_rank(sq);
    Color them = ~us;

    bitboard_t enemy_pawns = pos.pieces[them][PAWN];

    // Create mask for squares ahead on same file and adjacent files
    bitboard_t mask = 0;
    if (us == WHITE) {
        for (int r = rank + 1; r < 8; r++) {
            mask |= square_bb(make_square(file, r));
            if (file > 0) mask |= square_bb(make_square(file - 1, r));
            if (file < 7) mask |= square_bb(make_square(file + 1, r));
        }
    } else {
        for (int r = rank - 1; r >= 0; r--) {
            mask |= square_bb(make_square(file, r));
            if (file > 0) mask |= square_bb(make_square(file - 1, r));
            if (file < 7) mask |= square_bb(make_square(file + 1, r));
        }
    }

    return !(enemy_pawns & mask);
}

// Pawn structure evaluation
static int eval_pawn_structure(const position_t& pos, Color us) {
    int score = 0;
    bitboard_t our_pawns = pos.pieces[us][PAWN];
    bitboard_t pawns_copy = our_pawns;

    while (pawns_copy) {
        int sq = pop_lsb(pawns_copy);
        int file = square_file(sq);

        // Passed pawn bonus
        if (is_passed_pawn(pos, sq, us)) {
            static const int RANK_WEIGHT[8] = {0, 15, 20, 30, 45, 65, 90, 0};
            int rank = square_rank(sq);
            int rel_rank = (us == WHITE) ? rank : (7 - rank);
            score += RANK_WEIGHT[rel_rank];
        }

        // Isolated pawn penalty (no friendly pawns on adjacent files)
        if (!(our_pawns & ADJACENT_FILES[file])) {
            score -= 20;
        }

        // Doubled pawn penalty (multiple pawns on same file)
        if (popcount(our_pawns & FILE_MASKS[file]) > 1) {
            score -= 10;
        }
    }

    return score;
}

// King safety evaluation
static int eval_king_safety(const position_t& pos, Color us) {
    int score = 0;
    int king_sq = pos.king_square(us);
    int king_file = square_file(king_sq);
    int king_rank = square_rank(king_sq);

    bitboard_t our_pawns = pos.pieces[us][PAWN];

    // Pawn shield evaluation
    int shield_rank = (us == WHITE) ? king_rank + 1 : king_rank - 1;
    if (shield_rank >= 0 && shield_rank < 8) {
        // Frontal pawn worth more
        if (our_pawns & square_bb(make_square(king_file, shield_rank))) {
            score += 20;
        }

        // Edge pawns
        if (king_file > 0 && (our_pawns & square_bb(make_square(king_file - 1, shield_rank)))) {
            score += 10;
        }
        if (king_file < 7 && (our_pawns & square_bb(make_square(king_file + 1, shield_rank)))) {
            score += 10;
        }

        // Second rank protection
        int second_rank = (us == WHITE) ? king_rank + 2 : king_rank - 2;
        if (second_rank >= 0 && second_rank < 8) {
            for (int df = -1; df <= 1; df++) {
                int f = king_file + df;
                if (f >= 0 && f < 8 && (our_pawns & square_bb(make_square(f, second_rank)))) {
                    score += 5;
                }
            }
        }
    }

    // Open files near king penalty
    for (int df = -1; df <= 1; df++) {
        int f = king_file + df;
        if (f < 0 || f > 7) continue;

        bitboard_t file_mask = FILE_MASKS[f];
        bitboard_t all_pawns = pos.pieces[WHITE][PAWN] | pos.pieces[BLACK][PAWN];

        if (!(all_pawns & file_mask)) {
            score -= 30;  // Open file near king
        } else if (!(our_pawns & file_mask)) {
            score -= 15;  // Semi-open file
        }
    }

    return score;
}

// Pseudo-mobility evaluation (counts available squares for pieces)
static int eval_mobility(const position_t& pos, Color us) {
    int mobility = 0;
    bitboard_t our_pieces = pos.occupied[us];
    bitboard_t all_pieces = pos.occupied_all;

    // Knight mobility
    bitboard_t knights = pos.pieces[us][KNIGHT];
    while (knights) {
        int sq = pop_lsb(knights);
        mobility += popcount(KNIGHT_ATTACKS[sq] & ~our_pieces);
    }

    // Bishop mobility
    bitboard_t bishops = pos.pieces[us][BISHOP];
    while (bishops) {
        int sq = pop_lsb(bishops);
        mobility += popcount(bishop_attacks(sq, all_pieces) & ~our_pieces);
    }

    // Rook mobility
    bitboard_t rooks = pos.pieces[us][ROOK];
    while (rooks) {
        int sq = pop_lsb(rooks);
        mobility += popcount(rook_attacks(sq, all_pieces) & ~our_pieces);
    }

    // Queen mobility
    bitboard_t queens = pos.pieces[us][QUEEN];
    while (queens) {
        int sq = pop_lsb(queens);
        mobility += popcount(queen_attacks(sq, all_pieces) & ~our_pieces);
    }

    return mobility;
}

// Check if a piece is hanging (attacked but not defended)
static int eval_hanging(const position_t& pos, Color us) {
    int penalty = 0;
    Color them = ~us;

    // Check each piece type (except king)
    for (int pt = PAWN; pt < KING; pt++) {
        bitboard_t pieces = pos.pieces[us][pt];
        while (pieces) {
            int sq = pop_lsb(pieces);

            // Is this square attacked by enemy?
            if (pos.is_attacked(sq, them)) {
                // Is it defended by us?
                if (!pos.is_attacked(sq, us)) {
                    // Hanging! Apply penalty based on piece value
                    switch (pt) {
                        case QUEEN:  penalty += 200; break;
                        case ROOK:   penalty += 100; break;
                        case BISHOP: penalty += 50; break;
                        case KNIGHT: penalty += 50; break;
                        case PAWN:   penalty += 20; break;
                        default: break;
                    }
                }
            }
        }
    }

    return penalty;
}

int king_space(const position_t& pos, Color us) {
    const int ksq = pos.king_square(us);
    const int krank  = square_rank(ksq);
    const int kfile  = square_file(ksq);
    if ((us == WHITE && krank != 0) || (us == BLACK && krank != 7))
        return 0;

    const int dir = (us == WHITE) ? +1 : -1;
    const int fr  = krank + dir;

    if (fr < 0 || fr > 7) return 0; 
    bitboard_t front_mask = 0ULL;
    for (int df = -1; df <= 1; df++) {
        int nf = kfile + df;
        if (nf < 0 || nf > 7) continue;
        front_mask |= square_bb(make_square(nf, fr));
    }

    if ((pos.occupied_all & front_mask) == front_mask)
        return -80;

    return 0;
};


static constexpr int ROOK_OF_WEIGHT  = 15;
static constexpr int ROOK_SOF_WEIGHT = 8;
static constexpr int ROOK_7th = 15;

int rook_position_bonus(const position_t& pos, Color us) {
    const bitboard_t my_rooks   = pos.pieces[us][ROOK];
    const bitboard_t my_pawns   = pos.pieces[us][PAWN];
    const bitboard_t all_pawns  = pos.pieces[WHITE][PAWN] | pos.pieces[BLACK][PAWN];

    int out = 0;

    bitboard_t rooks = my_rooks;
    while (rooks) {
        int sq = pop_lsb(rooks);
        int file  = square_file(sq);
        int rank = square_rank(sq);
        
        //Open files
        bitboard_t fbb = FILE_MASKS[file];
        if ((all_pawns & fbb) == 0ULL) {
            out += ROOK_OF_WEIGHT;
        } else if ((my_pawns & fbb) == 0ULL) {
            out += ROOK_SOF_WEIGHT;
        };
        
        //Before last rank
        if((us == WHITE && rank == 6) || (us == BLACK && rank == 1)){
            out += ROOK_7th;
        };
    };
    return out;
};

static constexpr int KNIGHT_OUTPOST_BONUS = 30;

int knight_outpost_bonus(const position_t& pos, Color us){
    int out = 0;
    bitboard_t knights = pos.pieces[us][KNIGHT];
    bitboard_t my_pawns = pos.pieces[~us][PAWN];
    bitboard_t enemy_pawns = pos.pieces[~us][PAWN];


    while (knights) {
    int square = pop_lsb(knights);
    int rank = square_rank(square);
    bool advanced = (us==WHITE) ? (rank >= 3) : (rank <= 4);
    if (!advanced) continue;

    bitboard_t attacked_by_enemy_pawns = (us==WHITE) ? PAWN_ATTACKS[BLACK][square] : PAWN_ATTACKS[WHITE][square];
    bitboard_t defended_by_pawns = (us==WHITE) ? PAWN_ATTACKS[WHITE][square] : PAWN_ATTACKS[BLACK][square];
    if (enemy_pawns & attacked_by_enemy_pawns) continue;
    if(defended_by_pawns & my_pawns){
        out += KNIGHT_OUTPOST_BONUS;
    };
    };
    return out; 
};

// Comprehensive evaluation function
int player_t::eval(const position_t& pos) const {
    int score = 0;
    int phase = compute_phase(pos);
    int white_bishops = 0;
    int black_bishops = 0;

    // Evaluate each piece with material + PST
    for (int c = 0; c < COLOR_NB; c++) {
        Color color = static_cast<Color>(c);
        int sign = (c == WHITE) ? 1 : -1;

        // Pawns
        bitboard_t pawns = pos.pieces[c][PAWN];
        while (pawns) {
            int sq = pop_lsb(pawns);
            int pst_sq = (c == WHITE) ? sq : (sq ^ 56);  // Flip for black
            score += sign * (PIECE_VALUES[PAWN] + PAWN_PST[pst_sq]);
        }

        // Knights
        bitboard_t knights = pos.pieces[c][KNIGHT];
        while (knights) {
            int sq = pop_lsb(knights);
            int pst_sq = (c == WHITE) ? sq : (sq ^ 56);
            score += sign * (PIECE_VALUES[KNIGHT] + KNIGHT_PST[pst_sq]);
        }

        // Bishops
        bitboard_t bishops = pos.pieces[c][BISHOP];
        int bishop_count = 0;
        while (bishops) {
            int sq = pop_lsb(bishops);
            int pst_sq = (c == WHITE) ? sq : (sq ^ 56);
            score += sign * (PIECE_VALUES[BISHOP] + BISHOP_PST[pst_sq]);
            bishop_count++;
        }
        if (c == WHITE) white_bishops = bishop_count;
        else black_bishops = bishop_count;

        // Rooks
        bitboard_t rooks = pos.pieces[c][ROOK];
        while (rooks) {
            int sq = pop_lsb(rooks);
            int pst_sq = (c == WHITE) ? sq : (sq ^ 56);
            score += sign * (PIECE_VALUES[ROOK] + ROOK_PST[pst_sq]);
        }

        // Queens
        bitboard_t queens = pos.pieces[c][QUEEN];
        while (queens) {
            int sq = pop_lsb(queens);
            int pst_sq = (c == WHITE) ? sq : (sq ^ 56);
            score += sign * (PIECE_VALUES[QUEEN] + QUEEN_PST[pst_sq]);
        }

        // King (tapered evaluation)
        int king_sq = pos.king_square(color);
        int pst_sq = (c == WHITE) ? king_sq : (king_sq ^ 56);
        int king_mg = KING_PST_MG[pst_sq];
        int king_eg = KING_PST_EG[pst_sq];
        int king_pst = (phase * king_mg + (24 - phase) * king_eg) / 24;
        score += sign * (PIECE_VALUES[KING] + king_pst);
    }

    // Bishop pair bonus/ adapts with phase
    int bp = (phase * 60 + (24 - phase) * 20) / 24; 
    if (white_bishops >= 2) score += bp;
    if (black_bishops >= 2) score -= bp;

    // Pawn structure
    score += eval_pawn_structure(pos, WHITE);
    score -= eval_pawn_structure(pos, BLACK);

    // King safety (weighted less in endgame)
    if (phase > 6) {  // Only apply in middlegame
        score += eval_king_safety(pos, WHITE);
        score -= eval_king_safety(pos, BLACK);
    }

    // Mobility (weighted by 2)
    int white_mobility = eval_mobility(pos, WHITE);
    int black_mobility = eval_mobility(pos, BLACK);
    score += 2 * (white_mobility - black_mobility);

    // Hanging pieces penalty
    score -= eval_hanging(pos, WHITE);
    score += eval_hanging(pos, BLACK);

    score += king_space(pos, WHITE);
    score -= king_space(pos, BLACK);

    score +=rook_position_bonus(pos, WHITE);
    score -=rook_position_bonus(pos, BLACK);

    score += knight_outpost_bonus(pos, WHITE);
    score -= knight_outpost_bonus(pos, BLACK);

    // Mop-up evaluation: when ahead in material, drive enemy king to corner
    if (phase <= 6) {  // Only in endgame
        // Calculate material difference (excluding kings)
        int white_material = popcount(pos.pieces[WHITE][PAWN]) * PIECE_VALUES[PAWN] +
                             popcount(pos.pieces[WHITE][KNIGHT]) * PIECE_VALUES[KNIGHT] +
                             popcount(pos.pieces[WHITE][BISHOP]) * PIECE_VALUES[BISHOP] +
                             popcount(pos.pieces[WHITE][ROOK]) * PIECE_VALUES[ROOK] +
                             popcount(pos.pieces[WHITE][QUEEN]) * PIECE_VALUES[QUEEN];
        int black_material = popcount(pos.pieces[BLACK][PAWN]) * PIECE_VALUES[PAWN] +
                             popcount(pos.pieces[BLACK][KNIGHT]) * PIECE_VALUES[KNIGHT] +
                             popcount(pos.pieces[BLACK][BISHOP]) * PIECE_VALUES[BISHOP] +
                             popcount(pos.pieces[BLACK][ROOK]) * PIECE_VALUES[ROOK] +
                             popcount(pos.pieces[BLACK][QUEEN]) * PIECE_VALUES[QUEEN];
        int material_diff = white_material - black_material;

        // If significant advantage (roughly a minor piece or more), apply mop-up
        if (material_diff > 250) {
            // White is winning - push black king to corner, bring white king close
            int black_king = pos.king_square(BLACK);
            int white_king = pos.king_square(WHITE);
            int bk_file = square_file(black_king);
            int bk_rank = square_rank(black_king);

            // Distance from center (corners score highest)
            int center_dist = std::max(3 - bk_file, bk_file - 4) +
                              std::max(3 - bk_rank, bk_rank - 4);

            // Distance between kings (closer is better for winning side)
            int king_dist = std::max(std::abs(square_file(white_king) - bk_file),
                                     std::abs(square_rank(white_king) - bk_rank));

            score += center_dist * 10 + (7 - king_dist) * 5;
        } else if (material_diff < -250) {
            // Black is winning - push white king to corner, bring black king close
            int white_king = pos.king_square(WHITE);
            int black_king = pos.king_square(BLACK);
            int wk_file = square_file(white_king);
            int wk_rank = square_rank(white_king);

            int center_dist = std::max(3 - wk_file, wk_file - 4) +
                              std::max(3 - wk_rank, wk_rank - 4);

            int king_dist = std::max(std::abs(square_file(black_king) - wk_file),
                                     std::abs(square_rank(black_king) - wk_rank));

            score -= center_dist * 10 + (7 - king_dist) * 5;
        }
    }

    return score;
}

// returns least-significant bit index (0..63)
static inline int lsb_index(uint64_t b) { return __builtin_ctzll(b); }

static uint64_t attackers_to(const position_t& pos, int sq,
                                    Color side, uint64_t occ) {
    uint64_t result = 0ULL;

    // pawns (reverse attacks)
    if (side == WHITE)
        result |= pos.pieces[WHITE][PAWN] & PAWN_ATTACKS[BLACK][sq];
    else
        result |= pos.pieces[BLACK][PAWN] & PAWN_ATTACKS[WHITE][sq];

    // knights
    result |= pos.pieces[side][KNIGHT] & KNIGHT_ATTACKS[sq];

    //king is not allowed to attack

    // bishops + queens
    result |= bishop_attacks(sq, occ) &
                 (pos.pieces[side][BISHOP] | pos.pieces[side][QUEEN]);

    // rooks + queens
    result |= rook_attacks(sq, occ) &
                 (pos.pieces[side][ROOK] | pos.pieces[side][QUEEN]);

    return result & occ; // only pieces still on board
}

int player_t::see_capture(const position_t& pos, const move_t& mv) const {
    int from = make_square(mv.move[1], 7 - mv.move[0]);
    int to   = make_square(mv.move[3], 7 - mv.move[2]);

    int captured = pos.piece_on(to);

    // en-passant detection
    if (captured == NO_PIECE_TYPE &&
        pos.en_passant_sq == to &&
        pos.piece_on(from) == PAWN)
        captured = PAWN;

    if (captured == NO_PIECE_TYPE)
        return 0;

    uint64_t occ = pos.occupied_all;
    occ &= ~(1ULL << from);
    occ &= ~(1ULL << to);

    int gain[32];
    int depth = 0;
    gain[0] = PIECE_VALUES[captured];

    Color side = ~pos.side_to_move;

    while (true) {
        uint64_t atk = attackers_to(pos, to, side, occ);
        if (!atk) break;

        int p = PAWN;
        while (p < KING && !(atk & pos.pieces[side][p])){
            ++p;
            if (p == KING) {
                break;
            };
        };

        int sq = lsb_index(atk & pos.pieces[side][p]);

        depth++;
        gain[depth] = PIECE_VALUES[p] - gain[depth - 1];
        if (gain[depth] < 0){
            break;
        };

        occ &= ~(1ULL << sq);
        side = ~side;
    }

    while (--depth >= 0)
        gain[depth] = std::max(gain[depth], -gain[depth + 1]);

    return gain[0];
}

// Quiescence search
int player_t::quiescence(const position_t& pos, int color, int alpha, int beta,
               const std::chrono::steady_clock::time_point& start_time,
               double timeout_seconds, bool& timeout_flag) const {

    auto current_time = std::chrono::steady_clock::now();
    std::chrono::duration<double> elapsed = current_time - start_time;
    if (elapsed.count() >= timeout_seconds) {
        timeout_flag = true;
        return color * eval(pos);
    }

    int stand_pat = color * eval(pos);
    int best_val = stand_pat;

    if (best_val >= beta)
        return best_val;

    if (best_val > alpha)
        alpha = best_val;

    player_t side_to_move = {color == 1};

    std::vector<move_t> moves = side_to_move.get_moves(pos);
    side_to_move.order_moves(moves, pos);

    for (const move_t& move : moves) {
        // Search captures, promotions, and moves that give check
        int to_sq = make_square(move.move[3], 7 - move.move[2]);
        bool is_capture = !pos.is_empty(to_sq);
        bool is_promotion = move.is_promotion;

        if (is_capture) {
            if (see_capture(pos, move) < 0){
                continue;
            }
        }

        // Check if move gives check (only needed for filtering when not in check)
        bool gives_check = false;
        if (!is_capture && !is_promotion) {
            position_t temp = pos;
            temp.make_move(move);
            gives_check = temp.in_check();
        }

        if (!is_capture && !is_promotion && !gives_check)
            continue;

        position_t child = pos;
        child.make_move(move);

        int score = -quiescence(child, -color, -beta, -alpha, start_time, timeout_seconds, timeout_flag);

        if (timeout_flag)
            return alpha;

        if (score >= beta)
            return score;

        if (score > best_val)
            best_val = score;

        if (score > alpha)
            alpha = score;
    }

    return best_val;
}

// Negamax with alpha-beta pruning
int player_t::negamax(position_t& pos, int depth, int color, int alpha, int beta,
                      const std::chrono::steady_clock::time_point& start_time,
                      double timeout_seconds, bool& timeout_flag,
                      uint64_t current_key, int ply, bool allow_null) {

    auto current_time = std::chrono::steady_clock::now();
    std::chrono::duration<double> elapsed = current_time - start_time;
    if (elapsed.count() >= timeout_seconds) {
        timeout_flag = true;
        return color * eval(pos);
    }

    // 50-move rule: draw if 100 half-moves without pawn move or capture
    if (pos.halfmove_clock >= 100) {
        return 0;
    }

    // 3-fold repetition: draw if position occurred twice before
    int repetition_count = 0;
    for (uint64_t key : position_history) {
        if (key == current_key) {
            repetition_count++;
            if (repetition_count >= 2) {
                return 0;  // This would be the third occurrence
            }
        }
    }

    // Transposition table lookup
    int tt_best_from = -1, tt_best_to = -1;
    auto tt_it = TT_table.find(current_key);
    if (tt_it != TT_table.end()) {
        const TTEntry& entry = tt_it->second;
        tt_best_from = entry.best_move_from;
        tt_best_to = entry.best_move_to;

        if (entry.depth >= depth) {
            if (entry.flag == TTFlag::exact) {
                return entry.value;
            }
            if (entry.flag == TTFlag::lowerbound && entry.value >= beta) {
                return entry.value;
            }
            if (entry.flag == TTFlag::upperbound && entry.value <= alpha) {
                return entry.value;
            }
        }
    }

    player_t side_to_move = {color == 1};
    std::vector<move_t> moves = side_to_move.get_moves(pos);

    if (moves.size() == 0) {
        if (pos.in_check()) {
            // Prefer shorter mates: higher depth = closer to root = faster mate = more extreme score
            return -(MATE + depth);
        } else {
            return 0;  // Stalemate
        }
    }

    if (depth == 0) {
        return quiescence(pos, color, alpha, beta, start_time, timeout_seconds, timeout_flag);
    }

    // Null Move Pruning
    // If our position is so good that even passing (letting opponent move twice)
    // still causes a beta cutoff, we can prune this branch
    bool in_check = pos.in_check();
    if (allow_null && !in_check && depth >= 3) {
        // Check for zugzwang-prone positions (only king and pawns)
        // Skip null move if we have very few pieces
        Color us = (color == 1) ? WHITE : BLACK;
        bool has_pieces = pos.pieces[us][KNIGHT] || pos.pieces[us][BISHOP] ||
                          pos.pieces[us][ROOK] || pos.pieces[us][QUEEN];

        if (has_pieces) {
            // Make null move: just flip the side to move and clear en passant
            position_t null_pos = pos;
            null_pos.side_to_move = ~null_pos.side_to_move;
            null_pos.en_passant_sq = NO_SQUARE;

            // Adaptive reduction: R = 2 for shallow, R = 3 for deeper searches
            int R = (depth > 6) ? 3 : 2;

            uint64_t null_key = position_key_compute(null_pos);
            int null_score = -negamax(null_pos, depth - 1 - R, -color, -beta, -beta + 1,
                                      start_time, timeout_seconds, timeout_flag,
                                      null_key, ply + 1, false);  // Don't allow consecutive null moves

            if (timeout_flag) {
                return alpha;
            }

            // If null move still fails high, prune
            if (null_score >= beta) {
                return beta;
            }
        }
    }

    order_moves(moves, pos, ply);

    // Reverse Futility Pruning
    // If our position is so good that even a big margin won't help opponent, prune
    if (!in_check && depth <= 3 && abs(beta) < MATE - 100) {
        int static_eval = color * eval(pos);
        int margin = 150 * depth;  // 150 centipawns per ply

        if (static_eval - margin >= beta) {
            return static_eval - margin;
        }
    }

    // Move TT best move to front if available
    if (tt_best_from >= 0 && tt_best_to >= 0) {
        for (size_t i = 0; i < moves.size(); i++) {
            int from_sq = make_square(moves[i].move[1], 7 - moves[i].move[0]);
            int to_sq = make_square(moves[i].move[3], 7 - moves[i].move[2]);
            if (from_sq == tt_best_from && to_sq == tt_best_to) {
                std::swap(moves[0], moves[i]);
                break;
            }
        }
    }

    int max_value = -INF;
    int alpha_orig = alpha;
    move_t best_move = moves[0];

    for (size_t move_num = 0; move_num < moves.size(); move_num++) {
        const auto& move = moves[move_num];
        
        if (timeout_flag) {
            return max_value;
        }

        position_t child = pos;
        child.make_move(move);
        uint64_t child_key = position_key_compute(child);

        int value;
        int extension = 0;

        // Check Extension
        bool gives_check = child.in_check();
        if (gives_check) {
            extension = 1;
        }

        // Late Move Reduction
        int to_sq = make_square(move.move[3], 7 - move.move[2]);
        bool is_capture = !pos.is_empty(to_sq);
        
        if (move_num >= 4 && depth >= 3 && !is_capture &&
            !move.is_promotion && !gives_check && !in_check) {
            
            // Search at reduced depth first
            int reduction = 1;
            if (move_num > 6) reduction = 2;
            
            position_history.push_back(child_key);
            value = -negamax(child, depth - 1 - reduction + extension, -color, -alpha - 1, -alpha,
                            start_time, timeout_seconds, timeout_flag, child_key, ply + 1);
            position_history.pop_back();
            
            // Re-search at full depth if it beats alpha
            if (value > alpha) {
                position_history.push_back(child_key);
                value = -negamax(child, depth - 1 + extension, -color, -beta, -alpha,
                                start_time, timeout_seconds, timeout_flag, child_key, ply + 1);
                position_history.pop_back();
            }
        } else {
            // Normal full-depth search
            position_history.push_back(child_key);
            value = -negamax(child, depth - 1 + extension, -color, -beta, -alpha,
                            start_time, timeout_seconds, timeout_flag, child_key, ply + 1);
            position_history.pop_back();
        }

        if (value > max_value) {
            max_value = value;
            best_move = move;
        }

        if (value > alpha) {
            alpha = value;
        }
        if (alpha >= beta) {
            // Beta cutoff - store killer if it's a quiet move
            int to_sq = make_square(move.move[3], 7 - move.move[2]);
            if (pos.is_empty(to_sq) && !move.is_promotion) {
                store_killer(move, ply);
            }
            if (!is_capture) {
                int from_sq = make_square(move.move[1], 7 - move.move[0]);
                int color_idx = (color == 1) ? 0 : 1;
                history[color_idx][from_sq][to_sq] += depth * depth;
            }
            break;
        }
    }

    // Store in transposition table
    TTEntry entry;
    entry.value = max_value;
    entry.depth = depth;
    entry.best_move_from = make_square(best_move.move[1], 7 - best_move.move[0]);
    entry.best_move_to = make_square(best_move.move[3], 7 - best_move.move[2]);

    if (max_value <= alpha_orig)
        entry.flag = TTFlag::upperbound;
    else if (max_value >= beta)
        entry.flag = TTFlag::lowerbound;
    else
        entry.flag = TTFlag::exact;

    TT_table[current_key] = entry;

    return max_value;
}



// Find the best move using iterative deepening
move_t player_t::best_move(const position_t& pos, const std::vector<move_t>& history) {
    const double TIMEOUT_SECONDS = 9.0;
    auto start_time = std::chrono::steady_clock::now();

    zobrist_init();

    // Clear killer moves for fresh search
    for (int i = 0; i < MAX_PLY; i++) {
        killers[i][0] = move_t();
        killers[i][1] = move_t();
    }

    for (int c = 0; c < 2; c++) {
        for (int i = 0; i < 64; i++) {
            for (int j = 0; j < 64; j++) {
                this->history[c][i][j] = 0;
            }
        }
    }

    uint64_t root_key = position_key_compute(pos);

    // Initialize position history with root position
    position_history.clear();
    position_history.push_back(root_key);

    move_history = history;
    std::vector<move_t> moves = get_moves(pos);

    openingBook_t openingBook {};
    std::vector<move_t> opening_moves = openingBook.available_opening_moves(move_history);
    
    if(opening_moves.size() != 0 ){
        return opening_moves[0];
    }


    if (moves.empty()) {
        return move_t(0, 0, 0, 0);  // No legal moves
    }

    int color = is_white ? 1 : -1;

    move_t best = moves[0];
    move_t pv_move = moves[0];

    for (int depth = 1; depth <= 100; depth++) {
        bool timeout_flag = false;
        move_t current_best = moves[0];
        int best_value = -INF;

        auto current_time = std::chrono::steady_clock::now();
        std::chrono::duration<double> elapsed = current_time - start_time;
        if (elapsed.count() >= TIMEOUT_SECONDS) {
            break;
        }

        order_moves(moves, pos, 0);  // ply=0 at root

        // PV move ordering
        if (depth > 1) {
            for (size_t i = 0; i < moves.size(); i++) {
                if (moves[i] == pv_move) {
                    std::swap(moves[0], moves[i]);
                    break;
                }
            }
        }

        int alpha = -INF;
        int beta = INF;

        for (const auto& move : moves) {
            position_t child = pos;
            child.make_move(move);
            uint64_t child_key = position_key_compute(child);

            // Add position to history for repetition detection
            position_history.push_back(child_key);
            int value = -negamax(child, depth - 1, -color, -beta, -alpha, start_time, TIMEOUT_SECONDS, timeout_flag, child_key, 1);
            position_history.pop_back();

            if (timeout_flag) {
                return best;
            }

            if (value > best_value) {
                current_best = move;
                best_value = value;
            }

            if (value > alpha) {
                alpha = value;
            }
        }

        best = current_best;
        pv_move = current_best;
    }

    return best;
}
