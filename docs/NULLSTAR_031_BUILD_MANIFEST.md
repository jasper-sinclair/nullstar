# Nullstar 031 build manifest

Date: 2026-07-29

Status: **frozen development snapshot; confirmed parent for S03.**

## Source

- Snapshot: `C:\DEV\NULLSTAR\nullstar dev\nullstar 031`
- Branch: `codex/search-s02-root-time`
- Retained source commit:
  `42bd1ae search: add adaptive root time feedback`
- UCI identity: `Nullstar 031`
- Parent build: `030`
- Embedded network: `stm-base-epoch-29`
- Network SHA-256:
  `9711CF740BA0C564B62FB41C93CDD0DD9E41FD2960DDC54E8D627C5339A55FCD`
- Embedded `net.cpp` SHA-256:
  `E323DC98EE0C33F41C324279CB6D4AE58146BF0BC8DD1AE2D6A3ED57B6DF541C`

The confirmed match binary reported the experimental UCI identity
`Nullstar 030-S02-ROOT-TIME`. The retained source differs only in its UCI
identity and build/test metadata; its playing code and embedded network are
unchanged.

## Windows binary matrix

| Binary | Bytes | SHA-256 |
| --- | ---: | --- |
| `nullstar_mingw_avx2_nonpgo.exe` | 1,690,624 | `DB8EB8E8C087E29A36C7AB99BF304344E17BDDD84C7EA9712BF38A155D841BE1` |
| `nullstar_mingw_avx2_pgo.exe` | 1,680,384 | `75ED82BB6DFF09A4A30493CE378F359900FC331A664624576C32396B58BFDF9A` |
| `nullstar_mingw_native_nonpgo.exe` | 1,690,112 | `F58A8780A186873CFBC7775F12BD12431546BB6AC08017471CDB0FF39A3F2317` |
| `nullstar_mingw_native_pgo.exe` | 1,679,872 | `EF23D63B9380DBE328A1EF877AB5551E2269E36F1D4D0446876BF6A0D80A06F2` |
| `nullstar_msvc_nonpgo.exe` | 860,672 | `D37BD7A54A9E2C1297546B0C9E19E0A1ADF2BFC7D2C16B1696F754A71C69B06C` |
| `nullstar_msvc_pgo.exe` | 834,560 | `4ACCAD18737E8A807306749FA3AE8CC270D9C037A27A62C0C64DA2D51D0DE8D9` |

The MinGW binaries were built with MSYS2 GCC 15.2.0. The MSVC binaries were
built with Visual Studio Community 2026 18.8.2.

## Verification

The project verification script passed all six executables:

- exact UCI identity: `Nullstar 031`;
- UCI readiness: passed;
- perft 5: `4,865,609` for every executable;
- deterministic benchmark 10: `801,905` nodes for every executable; and
- verification-log SHA-256:
  `F19DE15D5626B319564D42C5D8A1A58FFFAE8109EB60ED9851FB2842AE9E364F`.

The retained playing source also passed the hash-table probe, adaptive
time-manager probe, PGO training/signature comparison, and 75 low-clock
move-return checks. Full details are recorded in
`docs/SEARCH_S02_ROOT_TIME.md`.

## Confirmed match result

| Games | W-D-L | Score | Ordo difference | CFS |
| ---: | ---: | ---: | ---: | ---: |
| 3,072 | 983-1319-770 | 53.47% | +24.4 Elo, error 4.5 | 100.0% |

The independent 2,048-game confirmation recorded zero time forfeits and zero
rules infractions with LittleBlitzer 2.91.

## Preservation decision

This directory is the independent canonical Nullstar 031 snapshot. It
contains the normal six Windows executables and its own Git repository.
Nullstar 030, the frozen public release, earlier snapshots, and all
LittleBlitzer evidence remain unmodified.
