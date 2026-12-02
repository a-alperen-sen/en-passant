#ifndef PLAYER_H
#define PLAYER_H

#include <array>
#include <vector>
#include <chrono>
#include <random>
#include <unordered_map>
#include <cstdint>

#include "position.h"
#include "move.h"

static constexpr int MAX_PLY = 64;

//structure of transposition tables
enum class TTFlag { exact, lowerbound, upperbound};

struct TTEntry {
    int value;
    int depth;
    TTFlag flag;
    int best_move_from;  // Best move from square (for move ordering)
    int best_move_to;    // Best move to square
};

struct player_t {
    bool is_white;

    // Killer moves table: 2 killers per ply
    move_t killers[MAX_PLY][2];
    int history[2][64][64]; 

    //move functions
    std::vector<move_t> get_moves(const position_t& pos) const;
    void order_moves(std::vector<move_t>& moves, const position_t& pos, int ply = 0) const;
    void store_killer(const move_t& move, int ply);

    //zobrist hashing
    static std::array<std::array<std::array<uint64_t, PIECE_TYPE_NB>, 64>, COLOR_NB> zobrist_pieces;
    static uint64_t zobrist_side_to_move;
    static uint64_t zobrist_castling[16];
    static uint64_t zobrist_en_passant[8];
    static bool zobrist_initialized;
    void zobrist_init();

    //board key, hashing table
    std::unordered_map<uint64_t, TTEntry> TT_table;
    uint64_t position_key_compute(const position_t& pos) const;

    // Position history for repetition detection
    std::vector<uint64_t> position_history;
    std::vector<move_t> move_history;

    //recursion functions
    int see_capture(const position_t& pos, const move_t& mv) const;
    int quiescence(const position_t& pos, int color, int alpha, int beta,
               const std::chrono::steady_clock::time_point& start_time,
               double timeout_seconds, bool& timeout_flag) const;
    int negamax(position_t& pos, int depth, int color, int alpha, int beta,
                const std::chrono::steady_clock::time_point& start_time,
                double timeout_seconds, bool& timeout_flag,
                uint64_t current_key, int ply, bool allow_null = true);
    move_t best_move(const position_t& pos, const std::vector<move_t>& history = {});

    // Position evaluation
    int eval(const position_t& pos) const;
};

#endif
