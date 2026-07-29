# Nullstar 032 warning-fix build

Date: 2026-07-30

Status: source verified; release packaging pending

## Provenance

Nullstar 032 is based on the verified Nullstar 031 source:

- Parent build: Nullstar 031
- Parent commit: `a72357b`
- UCI identity: `Nullstar 032`
- Network: unchanged `stm-base-epoch-29`
- Network SHA-256:
  `9711CF740BA0C564B62FB41C93CDD0DD9E41FD2960DDC54E8D627C5339A55FCD`

An earlier folder accidentally copied from the public Nullstar 027 repository
was preserved unchanged at:

`C:\DEV\NULLSTAR\work\nullstar_032_mistaken_027_base_20260730`

## Changes

- Give `uci_option::type` a safe default.
- Use a constant `std::string_view` for the piece-character table.
- Use a constant character array for the starting FEN.
- Construct the dynamically allocated UCI option map on first use.
- Replace the dynamic option-order vector with a constant array.
- Widen the NNUE accumulator element count before multiplication.
- Retain required `<cstring>` headers and suppress only the incorrect
  ReSharper unused-include diagnostics.
- Document the intentional non-owning `history` reference in `move_sort`.
- Value-initialize the board-state accumulator.
- Remove the unused `search.cpp` assertion header.
- Keep `net.h` self-contained with `<cstddef>` and `std::size_t`.

## Verification

Targeted clang-tidy checks were run with warnings treated as errors:

- `bugprone-throwing-static-initialization`
- `bugprone-implicit-widening-of-multiplication-result`
- `cppcoreguidelines-avoid-const-or-ref-data-members`

All passed.

Compiler and engine checks:

- MSVC Release x64: pass
- MinGW native non-PGO: pass with `-Wall -Wextra -Wpedantic`
- MinGW AVX2 non-PGO: pass with `-Wall -Wextra -Wpedantic`
- Exact UCI identity: pass
- Perft 5: `4,865,609`
- Benchmark 13: `2,917,511` nodes
- Exact deterministic benchmark parity with Nullstar 031: pass

Verified development binary hashes:

- MSVC non-PGO:
  `9E2ED08AD4F546CE28857F0D17F410ECF8DC61BFB047CEC4285817977E3859DD`
- MinGW native non-PGO:
  `56C609FBFBB80F7A482396901333384E8BF28A80B3D84E805E1B8D7B5AA22439`
- MinGW AVX2 non-PGO:
  `45992DD8B65947726BA564ADA64610C953B56F354706A1DD0396B401C9B26F6C`
