# Search S02: adaptive root-time feedback

Date: 2026-07-29

Status: **KEEP as Nullstar 031.**

S02 is based on the confirmed Nullstar 030 time-management snapshot. It does
not modify the embedded NNUE, evaluation, move ordering, pruning, reductions,
extensions, or transposition table.

## Change

Each completed iterative-deepening pass now records:

- the node effort spent on every root move, including aspiration re-searches;
- the number of consecutive depths for which the best move is stable;
- the score change from the previous completed depth; and
- the score change from a rolling four-depth average.

Those signals adjust only the S01B soft limit. The integer scale is:

```text
1000
+ clamp(160 - 45 * stable_depths, -160, 160)
+ clamp(3 * previous_score_drop + average_score_drop, -180, 360)
+ clamp((600 - best_move_effort_permille) / 2, -160, 160)
```

The result is clamped to 600 through 1600. A stable best move, improving
score, and concentrated root effort can stop the search sooner. An unstable
best move, falling score, and diffuse effort can allow more time.

The proven hard deadline, 30 ms overhead allowance, 25% low-clock reserve,
1,024-node deadline checks, and last-completed-iteration behavior are
unchanged.

## Build and regression verification

The confirmed experimental MSVC x64 PGO binary reported the unique identity
`Nullstar 030-S02-ROOT-TIME` and SHA-256
`9F5A176C77A51D5F58E7E4E01A664DCE6D7E7565541AC53EE6FC9A5B939A10C2`.

- project compiled with MSVC `/W4`;
- exact UCI identity and readiness passed;
- perft 5: `4,865,609`;
- deterministic benchmark 10: `801,905`, unchanged from Nullstar 030;
- PGO training and optimized benchmark signatures matched;
- hash-table probe passed;
- adaptive time-manager probe passed; and
- 75 PGO low-clock searches at 100+100 ms, 50+100 ms, and 30+0 ms all
  returned a legal-format move with no crash or missing move.

## LittleBlitzer results

Both runs used LittleBlitzer 2.91 at 1.0+0.1, one thread per engine, 32 MB
hash, 16 parallel games, paired randomized openings, and the established
adjudication settings.

| Run | W-D-L | Score | Ordo difference | CFS |
| --- | ---: | ---: | ---: | ---: |
| Initial, 1,024 games | 335-420-269 | 53.22% | +22.8 Elo, error 7.6 | 99.8% |
| Independent confirmation, 2,048 games | 648-899-501 | 53.56% | +25.2 Elo, error 5.4 | 100.0% |
| Combined, 3,072 games | 983-1319-770 | 53.47% | +24.4 Elo, error 4.5 | 100.0% |

The initial run was exactly balanced at 512 games with the candidate as each
color. Its 503 selected opening FENs were all balanced color-reversed pairs.
The confirmation was exactly balanced at 1,024 games per color, and all
1,011 selected FENs were balanced color-reversed pairs.

Every game had one valid `Termination` tag:

- initial: 663 adjudication, 361 normal;
- confirmation: 1,271 adjudication, 777 normal;
- time forfeits: 0; and
- rules infractions: 0.

Both LittleBlitzer processes exited 0 and completed with `illegal=0`.

## Preserved evidence

- Initial PGN:
  `C:\DEV\LB\batch_runs\20260729_nullstar_search_s02_root_time\01_s02_vs_030_1024\Results_1024.pgn`
  - SHA-256:
    `0A03605481DDA637F54A6042676309BCBCF7B17643AB079B0A04DB45A13BAB9F`
- Confirmation PGN:
  `C:\DEV\LB\batch_runs\20260729_nullstar_search_s02_root_time\02_s02_vs_030_2048_confirmation\Results_2048.pgn`
  - SHA-256:
    `FD22DCB31A5B010C5D5880FA5B2334E9E27FE424AE7CB3C4602039A67A1B5815`
- Combined PGN:
  `C:\DEV\LB\batch_runs\20260729_nullstar_search_s02_root_time\03_combined_3072\Results_combined_3072.pgn`
  - SHA-256:
    `9C520D09F6FF3CED81965F5A75D0D15D293D4171EAC45E2E613AC690A3075338`

## Decision

S02 is a statistically confirmed, timeout-clean improvement over Nullstar
030. The playing source is retained as Nullstar 031 and becomes the parent
for isolated S03 staged-move-picker work.
