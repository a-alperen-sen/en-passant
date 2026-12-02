#include "position.h"
#include "move.h"

#include <cmath>

void position_t::clear() {
    // Clear all piece bitboards
    for (int c = 0; c < COLOR_NB; c++) {
        for (int pt = 0; pt < PIECE_TYPE_NB; pt++) {
            pieces[c][pt] = 0ULL;
        }
        occupied[c] = 0ULL;
    }
    occupied_all = 0ULL;

    // Reset game state
    side_to_move = WHITE;
    castling = NO_CASTLING;
    en_passant_sq = NO_SQUARE;
    halfmove_clock = 0;
}

void position_t::set_startpos() {
    clear();

    // White pieces
    pieces[WHITE][PAWN]   = RANK_2;                              // a2-h2
    pieces[WHITE][KNIGHT] = square_bb(B1) | square_bb(G1);       // b1, g1
    pieces[WHITE][BISHOP] = square_bb(C1) | square_bb(F1);       // c1, f1
    pieces[WHITE][ROOK]   = square_bb(A1) | square_bb(H1);       // a1, h1
    pieces[WHITE][QUEEN]  = square_bb(D1);                       // d1
    pieces[WHITE][KING]   = square_bb(E1);                       // e1

    // Black pieces
    pieces[BLACK][PAWN]   = RANK_7;                              // a7-h7
    pieces[BLACK][KNIGHT] = square_bb(B8) | square_bb(G8);       // b8, g8
    pieces[BLACK][BISHOP] = square_bb(C8) | square_bb(F8);       // c8, f8
    pieces[BLACK][ROOK]   = square_bb(A8) | square_bb(H8);       // a8, h8
    pieces[BLACK][QUEEN]  = square_bb(D8);                       // d8
    pieces[BLACK][KING]   = square_bb(E8);                       // e8

    // Update occupancy bitboards
    for (int pt = 0; pt < PIECE_TYPE_NB; pt++) {
        occupied[WHITE] |= pieces[WHITE][pt];
        occupied[BLACK] |= pieces[BLACK][pt];
    }
    occupied_all = occupied[WHITE] | occupied[BLACK];

    // Initial game state
    side_to_move = WHITE;
    castling = ALL_CASTLING;
    en_passant_sq = NO_SQUARE;
    halfmove_clock = 0;
}

void position_t::set_piece(int sq, Color c, PieceType pt) {
    bitboard_t bb = square_bb(sq);
    pieces[c][pt] |= bb;
    occupied[c] |= bb;
    occupied_all |= bb;
}

void position_t::remove_piece(int sq, Color c, PieceType pt) {
    bitboard_t bb = square_bb(sq);
    pieces[c][pt] &= ~bb;
    occupied[c] &= ~bb;
    occupied_all &= ~bb;
}

void position_t::move_piece(int from_sq, int to_sq, Color c, PieceType pt) {
    bitboard_t from_to = square_bb(from_sq) | square_bb(to_sq);
    pieces[c][pt] ^= from_to;
    occupied[c] ^= from_to;
    occupied_all ^= from_to;
}

PieceType position_t::piece_on(int sq) const {
    bitboard_t bb = square_bb(sq);

    // Check if square is empty
    if (!(occupied_all & bb))
        return NO_PIECE_TYPE;

    // Find which piece type is on this square
    for (int c = 0; c < COLOR_NB; c++) {
        if (!(occupied[c] & bb))
            continue;
        for (int pt = 0; pt < PIECE_TYPE_NB; pt++) {
            if (pieces[c][pt] & bb)
                return PieceType(pt);
        }
    }

    return NO_PIECE_TYPE;
}

bool position_t::is_empty(int sq) const {
    return !(occupied_all & square_bb(sq));
}

bool position_t::is_attacked(int sq, Color by_color) const {
    // Check pawn attacks
    if (PAWN_ATTACKS[~by_color][sq] & pieces[by_color][PAWN])
        return true;

    // Check knight attacks
    if (KNIGHT_ATTACKS[sq] & pieces[by_color][KNIGHT])
        return true;

    // Check king attacks
    if (KING_ATTACKS[sq] & pieces[by_color][KING])
        return true;

    // Check bishop/queen attacks (diagonal)
    bitboard_t bishop_queen = pieces[by_color][BISHOP] | pieces[by_color][QUEEN];
    if (bishop_attacks(sq, occupied_all) & bishop_queen)
        return true;

    // Check rook/queen attacks (straight)
    bitboard_t rook_queen = pieces[by_color][ROOK] | pieces[by_color][QUEEN];
    if (rook_attacks(sq, occupied_all) & rook_queen)
        return true;

    return false;
}

bool position_t::in_check() const {
    return is_attacked(king_square(side_to_move), ~side_to_move);
}

// Helper to convert move_t coordinates to Square
// move_t uses: x=0 is rank 8, y=0 is file a
// Square uses: rank=0 is rank 1, file=0 is file a
static int move_coord_to_square(int x, int y) {
    int rank = 7 - x;  // Invert: x=0 -> rank 7, x=7 -> rank 0
    int file = y;
    return make_square(file, rank);
}

void position_t::make_move(const move_t& move) {
    int from_sq = move_coord_to_square(move.move[0], move.move[1]);
    int to_sq = move_coord_to_square(move.move[2], move.move[3]);

    Color us = side_to_move;
    Color them = ~us;

    // Find what piece is moving
    PieceType moving_piece = piece_on(from_sq);

    // Track if this is a capture (for halfmove clock)
    bool is_capture = false;

    // Reset en passant square (will be set if double pawn push)
    int old_ep_sq = en_passant_sq;
    en_passant_sq = NO_SQUARE;

    // Handle captures (including en passant)
    if (!is_empty(to_sq)) {
        is_capture = true;
        // Regular capture - remove the captured piece
        PieceType captured = piece_on(to_sq);
        remove_piece(to_sq, them, captured);

        // Update castling rights if a rook is captured
        if (captured == ROOK) {
            if (to_sq == A1) castling = CastlingRights(castling & ~WHITE_OOO);
            else if (to_sq == H1) castling = CastlingRights(castling & ~WHITE_OO);
            else if (to_sq == A8) castling = CastlingRights(castling & ~BLACK_OOO);
            else if (to_sq == H8) castling = CastlingRights(castling & ~BLACK_OO);
        }
    } else if (moving_piece == PAWN && to_sq == old_ep_sq) {
        // En passant capture - the captured pawn is not on to_sq
        is_capture = true;
        int captured_pawn_sq = (us == WHITE) ? to_sq - 8 : to_sq + 8;
        remove_piece(captured_pawn_sq, them, PAWN);
    }

    // Handle castling
    if (moving_piece == KING && std::abs(square_file(to_sq) - square_file(from_sq)) == 2) {
        // This is castling - move the rook too
        if (to_sq > from_sq) {
            // Kingside castling
            int rook_from = (us == WHITE) ? H1 : H8;
            int rook_to = (us == WHITE) ? F1 : F8;
            move_piece(rook_from, rook_to, us, ROOK);
        } else {
            // Queenside castling
            int rook_from = (us == WHITE) ? A1 : A8;
            int rook_to = (us == WHITE) ? D1 : D8;
            move_piece(rook_from, rook_to, us, ROOK);
        }
    }

    // Move the piece
    move_piece(from_sq, to_sq, us, moving_piece);

    // Handle pawn promotion
    if (move.is_promotion && moving_piece == PAWN) {
        // Remove pawn and add promoted piece
        remove_piece(to_sq, us, PAWN);

        // Convert promotion char to PieceType
        PieceType promoted;
        switch (move.promote_to) {
            case 'q': promoted = QUEEN; break;
            case 'r': promoted = ROOK; break;
            case 'b': promoted = BISHOP; break;
            case 'n': promoted = KNIGHT; break;
        }
        set_piece(to_sq, us, promoted);
    }

    // Handle double pawn push - set en passant square
    if (moving_piece == PAWN) {
        int rank_diff = square_rank(to_sq) - square_rank(from_sq);
        if (std::abs(rank_diff) == 2) {
            // Double pawn push - set en passant square to the square behind the pawn
            en_passant_sq = (us == WHITE) ? from_sq + 8 : from_sq - 8;
        }
    }

    // Update castling rights based on piece movement
    if (moving_piece == KING) {
        if (us == WHITE) {
            castling = CastlingRights(castling & ~(WHITE_OO | WHITE_OOO));
        } else {
            castling = CastlingRights(castling & ~(BLACK_OO | BLACK_OOO));
        }
    } else if (moving_piece == ROOK) {
        if (from_sq == A1) castling = CastlingRights(castling & ~WHITE_OOO);
        else if (from_sq == H1) castling = CastlingRights(castling & ~WHITE_OO);
        else if (from_sq == A8) castling = CastlingRights(castling & ~BLACK_OOO);
        else if (from_sq == H8) castling = CastlingRights(castling & ~BLACK_OO);
    }

    // Update halfmove clock (for 50-move rule)
    // Reset on pawn moves or captures, increment otherwise
    if (moving_piece == PAWN || is_capture) {
        halfmove_clock = 0;
    } else {
        halfmove_clock++;
    }

    // Switch side to move
    side_to_move = them;
}
