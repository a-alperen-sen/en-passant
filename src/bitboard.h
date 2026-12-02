#ifndef BITBOARD_H
#define BITBOARD_H

#include <cstdint>
#include <string>

using bitboard_t = uint64_t;
enum Square : int {
    A1, B1, C1, D1, E1, F1, G1, H1,
    A2, B2, C2, D2, E2, F2, G2, H2,
    A3, B3, C3, D3, E3, F3, G3, H3,
    A4, B4, C4, D4, E4, F4, G4, H4,
    A5, B5, C5, D5, E5, F5, G5, H5,
    A6, B6, C6, D6, E6, F6, G6, H6,
    A7, B7, C7, D7, E7, F7, G7, H7,
    A8, B8, C8, D8, E8, F8, G8, H8,
    NO_SQUARE = 64
};

// File masks (vertical columns)
constexpr bitboard_t FILE_A = 0x0101010101010101ULL;
constexpr bitboard_t FILE_B = 0x0202020202020202ULL;
constexpr bitboard_t FILE_C = 0x0404040404040404ULL;
constexpr bitboard_t FILE_D = 0x0808080808080808ULL;
constexpr bitboard_t FILE_E = 0x1010101010101010ULL;
constexpr bitboard_t FILE_F = 0x2020202020202020ULL;
constexpr bitboard_t FILE_G = 0x4040404040404040ULL;
constexpr bitboard_t FILE_H = 0x8080808080808080ULL;

// Rank masks (horizontal rows)
constexpr bitboard_t RANK_1 = 0x00000000000000FFULL;
constexpr bitboard_t RANK_2 = 0x000000000000FF00ULL;
constexpr bitboard_t RANK_3 = 0x0000000000FF0000ULL;
constexpr bitboard_t RANK_4 = 0x00000000FF000000ULL;
constexpr bitboard_t RANK_5 = 0x000000FF00000000ULL;
constexpr bitboard_t RANK_6 = 0x0000FF0000000000ULL;
constexpr bitboard_t RANK_7 = 0x00FF000000000000ULL;
constexpr bitboard_t RANK_8 = 0xFF00000000000000ULL;

// Masks for preventing wrap-around during shifts
constexpr bitboard_t NOT_FILE_A = ~FILE_A;
constexpr bitboard_t NOT_FILE_H = ~FILE_H;
constexpr bitboard_t NOT_FILE_AB = ~(FILE_A | FILE_B);
constexpr bitboard_t NOT_FILE_GH = ~(FILE_G | FILE_H);

// Square manipulation
constexpr int make_square(int file, int rank) { return rank * 8 + file; }
constexpr int square_file(int square) { return square & 7; }
constexpr int square_rank(int square) { return square >> 3; }
constexpr bitboard_t square_bb(int square) { return 1ULL << square; }

// Bit operations
inline int popcount(bitboard_t bb) { return __builtin_popcountll(bb); }
inline int lsb(bitboard_t bb) { return __builtin_ctzll(bb); }

inline int pop_lsb(bitboard_t& bb) {
    int square = lsb(bb);
    bb &= bb - 1;
    return square;
}

// Directional shifts
constexpr bitboard_t shift_north(bitboard_t bb) { return bb << 8; }
constexpr bitboard_t shift_south(bitboard_t bb) { return bb >> 8; }
constexpr bitboard_t shift_east(bitboard_t bb) { return (bb & NOT_FILE_H) << 1; }
constexpr bitboard_t shift_west(bitboard_t bb) { return (bb & NOT_FILE_A) >> 1; }
constexpr bitboard_t shift_north_east(bitboard_t bb) { return (bb & NOT_FILE_H) << 9; }
constexpr bitboard_t shift_north_west(bitboard_t bb) { return (bb & NOT_FILE_A) << 7; }
constexpr bitboard_t shift_south_east(bitboard_t bb) { return (bb & NOT_FILE_H) >> 7; }
constexpr bitboard_t shift_south_west(bitboard_t bb) { return (bb & NOT_FILE_A) >> 9; }

// Pre-computed attack tables for non-sliding pieces
extern bitboard_t KNIGHT_ATTACKS[64];
extern bitboard_t KING_ATTACKS[64];
extern bitboard_t PAWN_ATTACKS[2][64];

// Magic number structure - contains all info needed for a single square lookup
struct Magic {
    bitboard_t* attacks;  // Pointer to attack table for this square
    bitboard_t mask;      // Relevant occupancy mask (excludes edges)
    bitboard_t magic;     // Magic number for this square
    int shift;          // Right shift amount (64 - number of relevant bits)

    // Compute index into attack table given board occupancy
    unsigned index(bitboard_t occupancy) const {
        return ((occupancy & mask) * magic) >> shift;
    }
};

// Magic tables for rooks and bishops
extern Magic ROOK_MAGICS[64];
extern Magic BISHOP_MAGICS[64];

// Pre-computed attack tables
extern bitboard_t ROOK_ATTACKS[64][4096];   // Rooks have up to 12 relevant bits
extern bitboard_t BISHOP_ATTACKS[64][512];  // Bishops have up to 9 relevant bits

// Fast attack lookups
inline bitboard_t rook_attacks(int sq, bitboard_t occupancy) {
    return ROOK_MAGICS[sq].attacks[ROOK_MAGICS[sq].index(occupancy)];
}

inline bitboard_t bishop_attacks(int sq, bitboard_t occupancy) {
    return BISHOP_MAGICS[sq].attacks[BISHOP_MAGICS[sq].index(occupancy)];
}

inline bitboard_t queen_attacks(int sq, bitboard_t occupancy) {
    return rook_attacks(sq, occupancy) | bishop_attacks(sq, occupancy);
}

// Initialization functions
void init_attack_tables();
void init_magics();

#endif
