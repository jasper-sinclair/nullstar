# Nullstar 032 warning-fix build

Date: 2026-07-30

Status: verified public-release candidate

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

All passed. ReSharper analysis reported zero remaining warnings.

The complete MSVC and MinGW-w64 release matrix passed:

- exact UCI identity: `Nullstar 032`;
- UCI readiness;
- perft 5: `4,865,609`;
- deterministic benchmark 10: `801,905` nodes across all profiles;
- MSVC PGO training and optimized-search signature comparison;
- hash-table concurrency probe; and
- adaptive time-manager probe.

Final release binary hashes are recorded in
[`NULLSTAR_032_RELEASE_NOTES.md`](NULLSTAR_032_RELEASE_NOTES.md) and
[`NULLSTAR_032_BUILD_MANIFEST.md`](NULLSTAR_032_BUILD_MANIFEST.md).
