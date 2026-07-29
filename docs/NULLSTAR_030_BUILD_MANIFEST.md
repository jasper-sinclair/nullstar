# Nullstar 030 build manifest

Date: 2026-07-29

Status: **frozen development snapshot; testing and further development paused.**

## Source

- Snapshot: `C:\DEV\NULLSTAR\nullstar dev\nullstar 030`
- Branch: `codex/search-s01-time-management`
- Confirmed time-management source commit:
  `a019d20 experiment: harden time management deadlines`
- Nullstar 030 identity-preparation commit:
  `4f812a2 prepare Nullstar 030 time management build`
- UCI identity: `Nullstar 030`
- Parent build: `029`
- Embedded network: `stm-base-epoch-29`
- Network SHA-256:
  `9711CF740BA0C564B62FB41C93CDD0DD9E41FD2960DDC54E8D627C5339A55FCD`
- Embedded `net.cpp` SHA-256:
  `E323DC98EE0C33F41C324279CB6D4AE58146BF0BC8DD1AE2D6A3ED57B6DF541C`

Only build metadata, the development-build ledger, and the UCI identity differ
between the confirmed experiment commit and the Nullstar 030 preparation
commit. The playing source and embedded network are unchanged.

## Windows binary matrix

| Binary | Bytes | SHA-256 |
| --- | ---: | --- |
| `nullstar_mingw_avx2_nonpgo.exe` | 1,689,088 | `B25B10D50D711FD6E3620071AE663D6BE595B070383A016E41EB8D6872E2EEA0` |
| `nullstar_mingw_avx2_pgo.exe` | 1,678,336 | `DC63987EB7F365E6138CEDDE045A79DB2432B3A2494AF6E6FED528E19B7B36FF` |
| `nullstar_mingw_native_nonpgo.exe` | 1,688,064 | `9354B6A4735592EB4E6511C7FA44E158FF83E4096D0110E5ADB7CB11FCF20A0C` |
| `nullstar_mingw_native_pgo.exe` | 1,677,824 | `33C4E980F7C1EAB08B8B79D3AB54273D580C7215B08C9807174146087B37D99D` |
| `nullstar_msvc_nonpgo.exe` | 859,136 | `97875BDF2B1D8710160B064444D69A8D4AD1C2F38E5A8C0AF09DD99A7D49AFFE` |
| `nullstar_msvc_pgo.exe` | 834,048 | `90C8BEC99097D9C9265EB157D7BB7CF0DCC0EC414C43F45E9707A275C6BD3424` |

The MinGW binaries were built with MSYS2 GCC 15.2.0. The MSVC binaries were
built with Visual Studio Community 2026 18.8.12023.21.

## Verification

The project verification script passed all six executables:

- exact UCI identity: `Nullstar 030`
- UCI readiness: passed
- perft 5: `4,865,609` for every executable
- deterministic benchmark 10: `801,905` nodes for every executable
- verification-log SHA-256:
  `64C88F891E8EECB48F035A8AE0404834E6A0A8B343038A688D5CB470C7FC30C5`

The underlying confirmed experiment had also passed the transposition-table
probe and 75 low-clock move-return checks.

## Confirmed match result

The complete evidence and exact PGN hashes are recorded in
`docs/SEARCH_S01B_TIME_MANAGEMENT.md`.

| Games | W-D-L | Score | Ordo difference | CFS |
| ---: | ---: | ---: | ---: | ---: |
| 3,072 | 942-1307-823 | 51.94% | +13.6 Elo, error 4.8 | 99.9% |

The independent 2,048-game confirmation recorded zero time forfeits and zero
rules infractions with LittleBlitzer 2.91.

## Preservation decision

This directory is the independent canonical Nullstar 030 snapshot. It contains
the normal six Windows executables and its own Git repository. Nullstar 029,
the frozen public release, earlier snapshots, and test evidence were not
modified or promoted.
