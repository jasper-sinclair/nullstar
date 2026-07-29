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
- Retain required `<cstring>` and `<cstddef>` headers and suppress only the
  incorrect ReSharper unused-include diagnostics.
- Document the intentional non-owning `history` reference in `move_sort`.
- Value-initialize the board-state accumulator.
- Remove the unused `search.cpp` assertion header.
- Keep `net.h` self-contained with `<cstddef>` and `std::size_t`.
- Limit root time-feedback state variables to the iterative-deepening branch
  where they are used.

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
  `7BA25FE49A8EE6D95B054C60382532CB65D934EEAB1F7F95FDD7D23755084959`
- MinGW native non-PGO:
  `420E8E671015F55AE67DDEB331E393563C9A17D3263FBA6256AD46A4409820E7`
- MinGW AVX2 non-PGO:
  `9B616C7EC470CDE8F6FE469B5421EB46FD8F4A19EF7CB79356885B50D3760AA9`
