# Contributions
### Week 1  — Core piece & move infrastructure
- Implemented piece.h :core piece movement logic .
- Added absolute move generation with board safety checks (`within_board` helpers).
- Fixed multiple syntax and initialization errors during early integration (vectors).
- Resolved numerous merge conflicts and cleaned duplicated helper functions.

---

### Week 2 
- I was extremely sick this week, could not go to any classes Monday through Friday 
- I notified you as well as all my professors, and forwarded my medical certificate to the administration

---

### Week 3 
- Set up the first evaluation framework and material evaluation based on move evaluation rather than board evaluation .
- Added mating helpers and early king safety logic.
- Conducted debugging sessions to stabilize evaluation output.
- Research in subsequent weeks revealed the superiority of board evaluation rather than move evaluation

---

### Week 4
- Conducted deeper chess programming research to shift from move evaluation to board evaluation
- Developed a broader strategy for board evalutation with the team: midgame vs endgame evaluation
- A personal event prevented me from attending the TD this week

---

### Week 5 
- Implemented a first basic functioning board evaluator 
- Heuristic based on material, mobility, check and very basic king safety (frontal pawn shield)
- Evalutation based on shifting weights of different factors to value material, mobility differently as the game changed
- Vision: subsequently implement changing weights as game progresses and adding more and more factors
- Ultimately the team moved away from this to implement PST + Material evaluation

---

### Week 6 
- Implemented full UCI protocol to connect engine with Lichess.
- Added multiple main entry points (Leaderboard vs Lichess modes).
- Fixed mate-in-one detection issues and validated against Lichess games.
- Solved major merge conflicts after multi-branch integration.
- Implemented passed pawn evaluation,  doubled pawn detection, king safety evaluation logic in new framework
- Added pseudo-mobility helpers and improved attack/defense detection.
- Reviewed performance with the team looking at our bot play on lichess

---

### Week 7 
- Grouped all pawn structure evaluations into a unified scoring function + reworked doubled-pawn detection
- Added isolated pawn malus and refined hanging piece penalties.
- Introduced tapered endgame king evaluation with secondary PST.
- Tuned evaluation weights to improve trade handling and positional stability.
- Attempted to understand surprising captures near enemy king(i.e. capture of protected pieces by king, leading to recapture and         material loss), and trying to fix that
- Added some extra evaluation components in bitboard environment

