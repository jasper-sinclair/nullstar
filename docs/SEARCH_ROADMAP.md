# Nullstar search-modernization roadmap

The roadmap was recovered from the project discussion on 2026-07-29.
Each item is implemented and tested as an isolated experiment. A numbered
Nullstar snapshot is created only after an experiment is retained.

1. **S01: time management.** Modern soft/hard time management while
   preserving the last completed iteration.
   - Status: retained as Nullstar 030.
2. **S02: root search feedback.** Root-move tracking, best-move stability,
   score trend, and node-effort allocation.
   - Status: retained as Nullstar 031.
3. **S03: staged move picker.** TT move, good captures, strong quiets, bad
   captures, and remaining quiets, with staged capture/quiet generation.
4. **S04: search context and shallow pruning.** Improving signal and safer,
   broader shallow pruning.
5. **S05: correction histories.** Compensate for systematic NNUE evaluation
   errors.
6. **S06: forward pruning.** Verified null-move pruning, ProbCut, razoring,
   and SEE pruning, introduced and tested individually.
7. **S07: reductions and extensions.** Refined LMR and singular-extension
   logic.
8. **S08: TT and SMP.** Clustered/generational transposition table and
   improved Lazy SMP.

The frozen parent for S02 was Nullstar 030, whose confirmed time-management
experiment scored 51.94% over 3,072 games. S02 scored 53.47% over 3,072
games against that parent, with zero time forfeits and zero rules
infractions. Nullstar 031 is the frozen parent for S03.
