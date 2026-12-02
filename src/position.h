#ifndef POSITION_H
#define POSITION_H

#include "bitboard.h"

struct move_t;

// Colors
enum Color : int {
    WHITE = 0,
    BLACK = 1,
    COLOR_NB = 2
};

// Piece types
enum PieceType : int {
    PAWN = 0,
    KNIGHT = 1,
    BISHOP = 2,
    ROOK = 3,
    QUEEN = 4,
    KING = 5,
    PIECE_TYPE_NB = 6,
    NO_PIECE_TYPE = 6
};

// Castling rights
enum CastlingRights : int {
    NO_CASTLING = 0,
    WHITE_OO    = 1,  // 0001
    WHITE_OOO   = 2,  // 0010
    BLACK_OO    = 4,  // 0100
    BLACK_OOO   = 8,  // 1000
    ALL_CASTLING = WHITE_OO | WHITE_OOO | BLACK_OO | BLACK_OOO
};

// Helper to get opposite color
constexpr Color operator~(Color c) { return Color(c ^ 1); }

// Castling rights helpers
constexpr CastlingRights operator|(CastlingRights a, CastlingRights b) {
    return CastlingRights(int(a) | int(b));
}
constexpr CastlingRights operator&(CastlingRights a, CastlingRights b) {
    return CastlingRights(int(a) & int(b));
}
constexpr CastlingRights operator~(CastlingRights c) {
    return CastlingRights(~int(c) & ALL_CASTLING);
}

// position_t structure - represents the complete board state
struct position_t {
    // Piece bitboards
    bitboard_t pieces[COLOR_NB][PIECE_TYPE_NB];

    // Occupancy bitboards for fast queries
    bitboard_t occupied[COLOR_NB];  // All pieces of each color
    bitboard_t occupied_all;        // All pieces on board

    // Game state
    Color side_to_move;
    CastlingRights castling;
    int en_passant_sq;      // NO_SQUARE if no en passant possible
    int halfmove_clock;     // For 50-move rule (resets on pawn move or capture)

    // Initialize to empty board
    void clear();

    // Set up starting position
    void set_startpos();

    // Piece manipulation (updates all relevant bitboards)
    void set_piece(int sq, Color c, PieceType pt);
    void remove_piece(int sq, Color c, PieceType pt);
    void move_piece(int from_sq, int to_sq, Color c, PieceType pt);

    // Board queries
    PieceType piece_on(int sq) const;
    bool is_empty(int sq) const;

    // Get specific piece bitboards
    bitboard_t get_pieces(Color c, PieceType pt) const { return pieces[c][pt]; }
    bitboard_t get_pieces(Color c) const { return occupied[c]; }
    bitboard_t get_all_pieces() const { return occupied_all; }

    // Get king square for a color
    int king_square(Color c) const { return lsb(pieces[c][KING]); }

    // Check if a square is attacked by a given color
    bool is_attacked(int sq, Color by_color) const;

    // Check if side to move is in check
    bool in_check() const;

    // Make a move on the position (updates all state)
    void make_move(const move_t& move);
};

#endif
