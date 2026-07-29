# Search S01B: safe soft/hard time management

Date: 2026-07-29

Status: **KEEP as the confirmed search-development baseline.**

This experiment is based on the published Nullstar 029 source, whose UCI
identity is `Nullstar 027`. It does not modify or promote the frozen release.

## Change

S01 introduced separate soft and hard search time limits. Its aggregate
strength result was positive, but the 2,048-game confirmation produced nine
GUI-reported timeouts, so S01 was rejected as unsafe.

S01B retains the soft/hard allocation and adds:

- a 30 ms fixed overhead allowance;
- a further 25% low-clock reserve;
- hard-deadline checks every 1,024 main-thread nodes;
- deadline checks inside both alpha-beta and quiescence;
- per-node checking when a node limit is active; and
- the unambiguous UCI identity `Nullstar 027-S01B-TM-SAFE`.

The low-clock reserve clamps both the soft and hard limits to 75% of the clock
remaining after fixed overhead.

## Build and regression verification

- MSVC x64 Release PGO executable SHA-256:
  `D20D6E401742B2ED93BEE078DCBE31BBAC01BFB0A962FCC2A2052171340C4EF1`
- Nullstar 027 control executable SHA-256:
  `058BE11693E0A53DCE23C0DAC117D56BE78282E073C4BFCE2FA9A891F6FA53E2`
- exact UCI identity passed;
- perft 5: `4,865,609`;
- deterministic benchmark 10: `801,905` in both build profiles;
- transposition-table probe passed; and
- 75 low-clock searches at 100+100 ms, 50+100 ms, and 30+0 ms returned a
  move without a missing-move failure.

## LittleBlitzer results

All matches used 1.0+0.1, one thread per engine, 32 MB hash, 16 parallel
games, paired randomized openings, and the established adjudication settings.

| Run | W-D-L | Score | Ordo difference | CFS |
| --- | ---: | ---: | ---: | ---: |
| Initial, 1,024 games | 337-408-279 | 52.83% | +20.0 Elo, error 8.7 | 99.4% |
| Independent confirmation, 2,048 games | 605-899-544 | 51.49% | +10.4 Elo, error 6.0 | 97.2% |
| Combined, 3,072 games | 942-1307-823 | 51.94% | +13.6 Elo, error 4.8 | 99.9% |

The confirmation had exactly 1,024 games with S01B as White and 1,024 as
Black. It used 1,016 distinct opening FENs; every FEN occurred in a balanced
color-reversed pair, with eight FENs selected for two pairs.

## Machine-verified termination safety

The 2,048-game confirmation used LittleBlitzer 2.91, SHA-256
`1037145E6213E8BCEE3C9A46F2391F08CA5DCA94F9D9322B533EB2D7C5437C7D`.
All 2,048 games had one valid PGN `Termination` tag:

- `normal`: 763
- `adjudication`: 1,285
- `time forfeit`: 0
- `rules infraction`: 0

The process exited 0, the batch status completed 2,048/2,048 with
`illegal=0`, and the queue supervisor recorded `time_forfeits=0`.

## Preserved evidence

- Initial PGN:
  `C:\DEV\LB\batch_runs\20260729_nullstar_search_s01_tm\04_s01b_safe_vs_027_1024\Results_1024.pgn`
  - SHA-256:
    `A360FBCB38B36B6BDC7745C1A61FF332A0A252FC69513563F32140EAA4721305`
- Confirmation PGN:
  `C:\DEV\LB\batch_runs\20260729_nullstar_search_s01_tm\05_s01b_safe_vs_027_2048_confirmation\Results_2048.pgn`
  - SHA-256:
    `6C229233AB013B643990C537EA9A800994B1A1A1AB02C2FB160D653D17947829`
- Combined PGN:
  `C:\DEV\LB\batch_runs\20260729_nullstar_search_s01_tm\06_s01b_safe_combined_3072\Results_combined_3072.pgn`
  - SHA-256:
    `66BC3A6418E6292B74DEA0782FB7B28E196BB7AE6F7912BAD014F35B294DD9EF`

## Decision

S01B is a statistically confirmed, timeout-clean improvement over Nullstar
027 and should be retained as the parent for the next isolated search
experiment. This is an experiment-retention decision, not a release
promotion.
