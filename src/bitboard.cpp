#include "bitboard.h"

// Attack tables
bitboard_t KNIGHT_ATTACKS[64];
bitboard_t KING_ATTACKS[64];
bitboard_t PAWN_ATTACKS[2][64];

// Attack tables for sliding-pieces
Magic ROOK_MAGICS[64];
Magic BISHOP_MAGICS[64];
bitboard_t ROOK_ATTACKS[64][4096];
bitboard_t BISHOP_ATTACKS[64][512];

// Pre-calculated magic numbers
static const bitboard_t ROOK_MAGIC_NUMBERS[64] = {
    0x8a80104000800020ULL, 0x140002000100040ULL,  0x2801880a0017001ULL,  0x100081001000420ULL,
    0x200020010080420ULL,  0x3001c0002010008ULL,  0x8480008002000100ULL, 0x2080088004402900ULL,
    0x800098204000ULL,     0x2024401000200040ULL, 0x100802000801000ULL,  0x120800800801000ULL,
    0x208808088000400ULL,  0x2802200800400ULL,    0x2200800100020080ULL, 0x801000060821100ULL,
    0x80044006422000ULL,   0x100808020004000ULL,  0x12108a0010204200ULL, 0x140848010000802ULL,
    0x481828014002800ULL,  0x8094004002004100ULL, 0x4010040010010802ULL, 0x20008806104ULL,
    0x100400080208000ULL,  0x2040002120081000ULL, 0x21200680100081ULL,   0x20100080080080ULL,
    0x2000a00200410ULL,    0x20080800400ULL,      0x80088400100102ULL,   0x80004600042881ULL,
    0x4040008040800020ULL, 0x440003000200801ULL,  0x4200011004500ULL,    0x188020010100100ULL,
    0x14800401802800ULL,   0x2080040080800200ULL, 0x124080204001001ULL,  0x200046502000484ULL,
    0x480400080088020ULL,  0x1000422010034000ULL, 0x30200100110040ULL,   0x100021010009ULL,
    0x2002080100110004ULL, 0x202008004008002ULL,  0x20020004010100ULL,   0x2048440040820001ULL,
    0x101002200408200ULL,  0x40802000401080ULL,   0x4008142004410100ULL, 0x2060820c0120200ULL,
    0x1001004080100ULL,    0x20c020080040080ULL,  0x2935610830022400ULL, 0x44440041009200ULL,
    0x280001040802101ULL,  0x2100190040002085ULL, 0x80c0084100102001ULL, 0x4024081001000421ULL,
    0x20030a0244872ULL,    0x12001008414402ULL,   0x2006104900a0804ULL,  0x1004081002402ULL
};

static const bitboard_t BISHOP_MAGIC_NUMBERS[64] = {
    0x40040844404084ULL,   0x2004208a004208ULL,   0x10190041080202ULL,   0x108060845042010ULL,
    0x581104180800210ULL,  0x2112080446200010ULL, 0x1080820820060210ULL, 0x3c0808410220200ULL,
    0x4050404440404ULL,    0x21001420088ULL,      0x24d0080801082102ULL, 0x1020a0a020400ULL,
    0x40308200402ULL,      0x4011002100800ULL,    0x401484104104005ULL,  0x801010402020200ULL,
    0x400210c3880100ULL,   0x404022024108200ULL,  0x810018200204102ULL,  0x4002801a02003ULL,
    0x85040820080400ULL,   0x810102c808880400ULL, 0xe900410884800ULL,    0x8002020480840102ULL,
    0x220200865090201ULL,  0x2010100a02021202ULL, 0x152048408022401ULL,  0x20080002081110ULL,
    0x4001001021004000ULL, 0x800040400a011002ULL, 0xe4004081011002ULL,   0x1c004001012080ULL,
    0x8004200962a00220ULL, 0x8422100208500202ULL, 0x2000402200300c08ULL, 0x8646020080080080ULL,
    0x80020a0200100808ULL, 0x2010004880111000ULL, 0x623000a080011400ULL, 0x42008c0340209202ULL,
    0x209188240001000ULL,  0x400408a884001800ULL, 0x110400a6080400ULL,   0x1840060a44020800ULL,
    0x90080104000041ULL,   0x201011000808101ULL,  0x1a2208080504f080ULL, 0x8012020600211212ULL,
    0x500861011240000ULL,  0x180806108200800ULL,  0x4000020e01040044ULL, 0x300000261044000aULL,
    0x802241102020002ULL,  0x20906061210001ULL,   0x5a84841004010310ULL, 0x4010801011c04ULL,
    0xa010109502200ULL,    0x4a02012000ULL,       0x500201010098b028ULL, 0x8040002811040900ULL,
    0x28000010020204ULL,   0x6000020202d0240ULL,  0x8918844842082200ULL, 0x4010011029020020ULL
};

// Number of relevant bits for each square
static const int ROOK_RELEVANT_BITS[64] = {
    12, 11, 11, 11, 11, 11, 11, 12,
    11, 10, 10, 10, 10, 10, 10, 11,
    11, 10, 10, 10, 10, 10, 10, 11,
    11, 10, 10, 10, 10, 10, 10, 11,
    11, 10, 10, 10, 10, 10, 10, 11,
    11, 10, 10, 10, 10, 10, 10, 11,
    11, 10, 10, 10, 10, 10, 10, 11,
    12, 11, 11, 11, 11, 11, 11, 12
};

static const int BISHOP_RELEVANT_BITS[64] = {
    6, 5, 5, 5, 5, 5, 5, 6,
    5, 5, 5, 5, 5, 5, 5, 5,
    5, 5, 7, 7, 7, 7, 5, 5,
    5, 5, 7, 9, 9, 7, 5, 5,
    5, 5, 7, 9, 9, 7, 5, 5,
    5, 5, 7, 7, 7, 7, 5, 5,
    5, 5, 5, 5, 5, 5, 5, 5,
    6, 5, 5, 5, 5, 5, 5, 6
};

// Generate rook mask for a square
static bitboard_t rook_mask(int sq) {
    bitboard_t mask = 0ULL;
    int rank = square_rank(sq);
    int file = square_file(sq);

    for (int r = rank + 1; r < 7; r++)
        mask |= square_bb(make_square(file, r));
    for (int r = rank - 1; r > 0; r--)
        mask |= square_bb(make_square(file, r));
    for (int f = file + 1; f < 7; f++)
        mask |= square_bb(make_square(f, rank));
    for (int f = file - 1; f > 0; f--)
        mask |= square_bb(make_square(f, rank));

    return mask;
}

// Generate bishop mask for a square
static bitboard_t bishop_mask(int sq) {
    bitboard_t mask = 0ULL;
    int rank = square_rank(sq);
    int file = square_file(sq);

    for (int r = rank + 1, f = file + 1; r < 7 && f < 7; r++, f++)
        mask |= square_bb(make_square(f, r));
    for (int r = rank + 1, f = file - 1; r < 7 && f > 0; r++, f--)
        mask |= square_bb(make_square(f, r));
    for (int r = rank - 1, f = file + 1; r > 0 && f < 7; r--, f++)
        mask |= square_bb(make_square(f, r));
    for (int r = rank - 1, f = file - 1; r > 0 && f > 0; r--, f--)
        mask |= square_bb(make_square(f, r));

    return mask;
}

// Compute rook attacks for a given square and occupancy
static bitboard_t rook_attacks_slow(int sq, bitboard_t occupancy) {
    bitboard_t attacks = 0ULL;
    int rank = square_rank(sq);
    int file = square_file(sq);

    for (int r = rank + 1; r <= 7; r++) {
        bitboard_t sqBB = square_bb(make_square(file, r));
        attacks |= sqBB;
        if (occupancy & sqBB) break;
    }
    for (int r = rank - 1; r >= 0; r--) {
        bitboard_t sqBB = square_bb(make_square(file, r));
        attacks |= sqBB;
        if (occupancy & sqBB) break;
    }
    for (int f = file + 1; f <= 7; f++) {
        bitboard_t sqBB = square_bb(make_square(f, rank));
        attacks |= sqBB;
        if (occupancy & sqBB) break;
    }
    for (int f = file - 1; f >= 0; f--) {
        bitboard_t sqBB = square_bb(make_square(f, rank));
        attacks |= sqBB;
        if (occupancy & sqBB) break;
    }

    return attacks;
}

// Compute bishop attacks for a given square and occupancy
static bitboard_t bishop_attacks_slow(int sq, bitboard_t occupancy) {
    bitboard_t attacks = 0ULL;
    int rank = square_rank(sq);
    int file = square_file(sq);

    for (int r = rank + 1, f = file + 1; r <= 7 && f <= 7; r++, f++) {
        bitboard_t sqBB = square_bb(make_square(f, r));
        attacks |= sqBB;
        if (occupancy & sqBB) break;
    }
    for (int r = rank + 1, f = file - 1; r <= 7 && f >= 0; r++, f--) {
        bitboard_t sqBB = square_bb(make_square(f, r));
        attacks |= sqBB;
        if (occupancy & sqBB) break;
    }
    for (int r = rank - 1, f = file + 1; r >= 0 && f <= 7; r--, f++) {
        bitboard_t sqBB = square_bb(make_square(f, r));
        attacks |= sqBB;
        if (occupancy & sqBB) break;
    }
    for (int r = rank - 1, f = file - 1; r >= 0 && f >= 0; r--, f--) {
        bitboard_t sqBB = square_bb(make_square(f, r));
        attacks |= sqBB;
        if (occupancy & sqBB) break;
    }

    return attacks;
}

// Generate all occupancy variations for a given mask
static bitboard_t index_to_occupancy(int index, int bits, bitboard_t mask) {
    bitboard_t occupancy = 0ULL;
    for (int i = 0; i < bits; i++) {
        int sq = pop_lsb(mask);
        if (index & (1 << i))
            occupancy |= square_bb(sq);
    }
    return occupancy;
}

void init_magics() {
    // Initialize rook magics
    for (int sq = 0; sq < 64; sq++) {
        ROOK_MAGICS[sq].mask = rook_mask(sq);
        ROOK_MAGICS[sq].magic = ROOK_MAGIC_NUMBERS[sq];
        ROOK_MAGICS[sq].shift = 64 - ROOK_RELEVANT_BITS[sq];
        ROOK_MAGICS[sq].attacks = ROOK_ATTACKS[sq];

        // Fill attack table for all possible occupancies
        int numOccupancies = 1 << ROOK_RELEVANT_BITS[sq];
        for (int i = 0; i < numOccupancies; i++) {
            bitboard_t occupancy = index_to_occupancy(i, ROOK_RELEVANT_BITS[sq], ROOK_MAGICS[sq].mask);
            unsigned idx = ROOK_MAGICS[sq].index(occupancy);
            ROOK_ATTACKS[sq][idx] = rook_attacks_slow(sq, occupancy);
        }
    }

    // Initialize bishop magics
    for (int sq = 0; sq < 64; sq++) {
        BISHOP_MAGICS[sq].mask = bishop_mask(sq);
        BISHOP_MAGICS[sq].magic = BISHOP_MAGIC_NUMBERS[sq];
        BISHOP_MAGICS[sq].shift = 64 - BISHOP_RELEVANT_BITS[sq];
        BISHOP_MAGICS[sq].attacks = BISHOP_ATTACKS[sq];

        // Fill attack table for all possible occupancies
        int numOccupancies = 1 << BISHOP_RELEVANT_BITS[sq];
        for (int i = 0; i < numOccupancies; i++) {
            bitboard_t occupancy = index_to_occupancy(i, BISHOP_RELEVANT_BITS[sq], BISHOP_MAGICS[sq].mask);
            unsigned idx = BISHOP_MAGICS[sq].index(occupancy);
            BISHOP_ATTACKS[sq][idx] = bishop_attacks_slow(sq, occupancy);
        }
    }
}

void init_attack_tables() {
    // Knight attacks
    for (int sq = 0; sq < 64; sq++) {
        bitboard_t bb = square_bb(sq);
        KNIGHT_ATTACKS[sq] =
            ((bb << 17) & NOT_FILE_A) |   // up 2, right 1
            ((bb << 15) & NOT_FILE_H) |   // up 2, left 1
            ((bb << 10) & NOT_FILE_AB) |  // up 1, right 2
            ((bb << 6)  & NOT_FILE_GH) |  // up 1, left 2
            ((bb >> 6)  & NOT_FILE_AB) |  // down 1, right 2
            ((bb >> 10) & NOT_FILE_GH) |  // down 1, left 2
            ((bb >> 15) & NOT_FILE_A) |   // down 2, right 1
            ((bb >> 17) & NOT_FILE_H);    // down 2, left 1
    }

    // King attacks
    for (int sq = 0; sq < 64; sq++) {
        bitboard_t bb = square_bb(sq);
        KING_ATTACKS[sq] =
            shift_north(bb) | shift_south(bb) |
            shift_east(bb)  | shift_west(bb)  |
            shift_north_east(bb) | shift_north_west(bb) |
            shift_south_east(bb) | shift_south_west(bb);
    }

    // Pawn attacks (white = 0, black = 1)
    for (int sq = 0; sq < 64; sq++) {
        bitboard_t bb = square_bb(sq);
        PAWN_ATTACKS[0][sq] = shift_north_east(bb) | shift_north_west(bb);
        PAWN_ATTACKS[1][sq] = shift_south_east(bb) | shift_south_west(bb);
    }

    // Initialize magic bitboards for sliding pieces
    init_magics();
}

