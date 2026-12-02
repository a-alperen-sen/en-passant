# en-passant

A UCI chess engine in C++20, written by a team of four for a course project at École
polytechnique (2025): Adrien Duvernay, Ketevan Gogishvili, Ted Qamo and A. Alperen Sen. What each
of us did is in `README.<name>.md`; the team's git workflow is in `CONTRIBUTING.md`.

Magic-bitboard move generation, alpha-beta search with null-move pruning, a transposition table,
killer and MVV-LVA move ordering, and an opening book.

## Build

```sh
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/en-passant-uci    # speaks UCI: load it in any UCI GUI (Cute Chess, Arena, …)
```

`build/en-passant` is the course's file-based interface.
