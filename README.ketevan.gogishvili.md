# WEEK 1

- Implemented board.h and board.cpp, which:
    - generates initial configuration of the board and creates pieces
    - moves pieces on the board using update_move(), reaching the final configuration of the board

# WEEK 2

- Implemented castling
- Implemented en passant
- Implemented printing of the board in terminal for testing purposes
- Modified logic for pawn's double moves
- Debugged castling/en passant
- Implemented forced en passant move when possible

# WEEK 3
Fixed en-passant and castling, modified logic of removing double pawn moves

# WEEK 4
Implemented opening_t and openingBook_t, added many openings and the logic to identify the sequence and play the following move, did various bugfixes

# WEEK 5
Started working on the endgame logic with KQK positioning, algorithm for shrinking the box of the king (pushed to a branch that got lost)

# WEEK 6
Tried linking the chessbot with Cutechess engine, cleaned up the code and wrote comments explaining everything, continued experimenting with endgames.

# WEEK 7
Implemented Late Move Reductions, Check Extensions, History Heuristic, and Reverse Futility Pruning to enable the engine to search 2-3 plies deeper while improving move ordering and tactical strength. Updated player_t to be suitable with openings, tried fixing killer-moves.

remark: some branches I was working on and committing to actively got deleted afterwards, mainly related to openings/endgames, I don't know if those commits are visible anymore
