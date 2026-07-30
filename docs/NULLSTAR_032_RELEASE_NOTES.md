# Nullstar 032 release notes

Released: 30 July 2026

Nullstar 032 is the third public binary release of Nullstar, an experimental
Windows x64 UCI chess engine by Jasper Sinclair. It introduces modern bounded
time management and root-search feedback while retaining Jasper Sinclair's
`stm-base` epoch 29 NNUE network and the verified search foundation of
Nullstar 027.

## Strength test

Nullstar 032 completed a 10,240-game gauntlet against an expanded 17-engine
version of the local strong pool:

```text
Rating: 3112 (Ordo error 6.4)
Wins:   5108
Draws:  2347
Losses: 2785
Score:  61.34%
```

Test conditions:

- 32 MB hash;
- 1000 ms base time plus 100 ms increment;
- 24 concurrent games;
- adjudication at 500 centipawns for six moves;
- draw adjudication at 120 moves;
- randomized 31,526-position `book.epd`;
- 17 opponents; and
- Ordo anchor rating 3020.125.

The PGN contains exactly 10,240 Result tags and 10,240 Termination tags.
Nullstar recorded zero time forfeits and zero illegal moves. Four opponent
time forfeits were recorded, all by GOOB 1.8.9. The completed PGN SHA-256 is
`998FF70304C18CB8A942F373D073222066EC3711A39FADAFC62EAF032BFE780E`.

This run added GOOB 1.8.9 to the 16-opponent pool documented for Nullstar 027,
so the two Ordo ratings are not presented as a strictly paired Elo
comparison.

## Changes from Nullstar 027

- replaces the fixed remaining-time allocation with bounded soft and hard
  time limits;
- reserves clock time for scheduling, communication, and low-clock safety;
- checks the hard deadline periodically inside both the main search and
  quiescence search;
- stops at the adaptive soft limit only after completing an
  iterative-deepening iteration;
- preserves the last fully completed principal variation and score if the
  hard deadline interrupts a later iteration;
- tracks root-move node effort;
- adapts the soft limit using root best-move stability, recent score trend,
  and root-node concentration;
- adds focused time-manager regression probes;
- gives UCI options and board-state accumulators safe default
  initialization;
- replaces throwing static string containers with constant views or arrays;
- hardens NNUE pointer-offset arithmetic;
- resolves the remaining targeted ReSharper and clang-tidy diagnostics; and
- retains the `stm-base` epoch 29 NNUE network and the quantized-inference,
  search-correctness, and transposition-table improvements from Nullstar 027.

## NNUE network

The network is unchanged from Nullstar 027. It was selected at epoch 29 from
a completed 30-epoch training run with a validation loss of `0.413940`. It is
embedded in every executable; no separate network file is required.

| Artifact | Bytes | SHA-256 |
| --- | ---: | --- |
| Quantized `network_stm_base_epoch_29.bin` | 394,754 | `9711CF740BA0C564B62FB41C93CDD0DD9E41FD2960DDC54E8D627C5339A55FCD` |
| Generated `src/net.cpp` | 2,492,329 | `E323DC98EE0C33F41C324279CB6D4AE58146BF0BC8DD1AE2D6A3ED57B6DF541C` |

## Windows binaries

Build scripts write generated executables to the ignored local `binaries/`
directory. Publish the six executables as GitHub Release assets; do not
commit them to the source tree.

| Binary | Bytes | SHA-256 |
| --- | ---: | --- |
| `nullstar_msvc_nonpgo.exe` | 860,672 | `31D3E059859097DBC0CD0634709E17F030B474F92981E12C096F56F7D8DDF997` |
| `nullstar_msvc_pgo.exe` | 833,536 | `8D6F270F971B47D192405AF13001F5940C525E4A707A87A35B28E89A8B9F3C26` |
| `nullstar_mingw_native_nonpgo.exe` | 1,690,624 | `420E8E671015F55AE67DDEB331E393563C9A17D3263FBA6256AD46A4409820E7` |
| `nullstar_mingw_native_pgo.exe` | 1,678,336 | `F390E5F22D522BC6CE46C1398B5DCEE23D6AD2F9F62237E6A1454846E67160C0` |
| `nullstar_mingw_avx2_nonpgo.exe` | 1,691,648 | `9B616C7EC470CDE8F6FE469B5421EB46FD8F4A19EF7CB79356885B50D3760AA9` |
| `nullstar_mingw_avx2_pgo.exe` | 1,677,824 | `FAB84CCD5E9CBEEC49BA1D0C0842644B7C0AB9D178852835564458EB974C70D4` |

The distributed MinGW `native` binaries were built on an Intel Core i9-13900K
and are intended for that processor or CPUs supporting an equivalent or
greater instruction set. For broader compatibility, use the MinGW `avx2`
binaries, which target x86-64-v3 and require AVX2, BMI2, and related
instructions. The MSVC release binaries also require AVX2.

All six binaries passed UCI identification, readiness, normal termination,
the 4,865,609-node depth-5 start-position perft, and the 801,905-node
deterministic depth-10 benchmark. Cross-compiler and cross-profile benchmark
results matched. The hash-table concurrency probe, adaptive time-manager
probe, and MSVC PGO training/signature comparison passed.

## Source and license

Nullstar is distributed under `GPL-3.0-only`. The repository contains the
engine source, embedded network source, training tools, embedding utility,
build instructions, test methodology, and provenance documentation. Generated
datasets, checkpoints, local Python environments, build objects, and
executables are not stored in source control.

The concise GitHub release description is
[`GITHUB_RELEASE_032.md`](GITHUB_RELEASE_032.md).
