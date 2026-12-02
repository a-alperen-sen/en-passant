# WEEK 1

- Tested workflow.md to ensure that it is functional.
- Designed and implemented the method is_legal to ensure the validity of common moves.
    - Covered basic rules for all pieces
    - Implemented is_attacked to ensure that moves do not leave the king in check

# WEEK 2

- Conducted general bug fixes, including syntax and logic errors
- Implemented a system of relative moves for pieces
- Redesigned the code logic for clarity
- Helped in the implementation of a basic evaluation heuristic

# WEEK 3

- Modified is_attacked as a board function
- Tested with random games, ensuring 100% legality
    - Created tests testing en passant, promotion and castling situations
- Began designing an endgame evaluation logic

# WEEK 4

- Continued the process of designing an endgame evaluation logic
- Researched ways to implement evaluation that can be reversed
- Conducted general bug fixes

# WEEK 5

- Assisted in the implementation of Piece-Square Tables
    - Implemented PSTs leading to endgames
- Tested the recursive evaluation with random and non-random games

# WEEK 6

- Implemented quiescence search for optimizing the recursion
- Implemented transposition tables
    - Research ways to optimize efficiency in the tables
- Researched ways to extend the recursion for the upcoming final week
    - Delta pruning
    - Principal Variation method

# WEEK 7

- Tested the bot throughout the week to sort out the final bugs
- Helped in cleaning unused functions 
- Helped in the bitboard implementation for player.cpp
- Implemented SEE (Static Exchange Evaluation)
- Started the implementation of killer moves
