# Nullstar 032 build manifest

Date: 2026-07-30

Status: **verified public-release candidate**

## Source

- Repository: `C:\DEV\NULLSTAR\nullstar`
- Playing-source commit:
  `d33edcb finish Nullstar 032 ReSharper cleanup`
- UCI identity: `Nullstar 032`
- Parent build: `031`
- Playing-equivalent source: `031`
- Embedded network: `stm-base-epoch-29`
- Network SHA-256:
  `9711CF740BA0C564B62FB41C93CDD0DD9E41FD2960DDC54E8D627C5339A55FCD`
- Embedded `net.cpp` SHA-256:
  `E323DC98EE0C33F41C324279CB6D4AE58146BF0BC8DD1AE2D6A3ED57B6DF541C`

## Windows binary matrix

| Binary | Bytes | SHA-256 |
| --- | ---: | --- |
| `nullstar_msvc_nonpgo.exe` | 860,672 | `31D3E059859097DBC0CD0634709E17F030B474F92981E12C096F56F7D8DDF997` |
| `nullstar_msvc_pgo.exe` | 833,536 | `8D6F270F971B47D192405AF13001F5940C525E4A707A87A35B28E89A8B9F3C26` |
| `nullstar_mingw_native_nonpgo.exe` | 1,690,624 | `420E8E671015F55AE67DDEB331E393563C9A17D3263FBA6256AD46A4409820E7` |
| `nullstar_mingw_native_pgo.exe` | 1,678,336 | `F390E5F22D522BC6CE46C1398B5DCEE23D6AD2F9F62237E6A1454846E67160C0` |
| `nullstar_mingw_avx2_nonpgo.exe` | 1,691,648 | `9B616C7EC470CDE8F6FE469B5421EB46FD8F4A19EF7CB79356885B50D3760AA9` |
| `nullstar_mingw_avx2_pgo.exe` | 1,677,824 | `FAB84CCD5E9CBEEC49BA1D0C0842644B7C0AB9D178852835564458EB974C70D4` |

The MinGW binaries were built with MSYS2 GCC 15.2.0. The MSVC binaries were
built with Visual Studio Community 2026 18.8.2. The distributed MinGW
`native` binaries were compiled on an Intel Core i9-13900K and are intended
for that processor or CPUs supporting an equivalent or greater instruction
set.

## Verification

The project verification script passed exactly the six release executables:

- exact UCI identity: `Nullstar 032`;
- UCI readiness;
- perft 5: `4,865,609` for every executable;
- deterministic benchmark 10: `801,905` nodes for every executable; and
- exact cross-compiler/profile benchmark agreement.

The MSVC PGO profile was retrained from scratch and its optimized executable
matched the training search signature. The hash-table concurrency probe and
adaptive time-manager probe also passed.

## Release test

| Games | W-D-L | Score | Ordo rating | Error |
| ---: | ---: | ---: | ---: | ---: |
| 10,240 | 5108-2347-2785 | 61.34% | 3112 | 6.4 |

- Time control: 1000 ms + 100 ms
- Parallel games: 24
- Opponents: 17
- Ordo anchor: 3020.125
- Nullstar time forfeits: 0
- Nullstar illegal moves: 0
- Tested executable:
  `nullstar_mingw_avx2_pgo.exe`
- Tested executable SHA-256:
  `FAB84CCD5E9CBEEC49BA1D0C0842644B7C0AB9D178852835564458EB974C70D4`
- PGN SHA-256:
  `998FF70304C18CB8A942F373D073222066EC3711A39FADAFC62EAF032BFE780E`
- Ordo report SHA-256:
  `A518CB6DE81E7044AC6F60988A34C5376F98B86937D44993ED3A83FC136F9067`

The PGN contains exactly 10,240 Result tags and 10,240 Termination tags. Four
opponent time forfeits were recorded, all by GOOB 1.8.9.
