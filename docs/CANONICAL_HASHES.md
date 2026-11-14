# Canonical hashes and references (AP-BT)

The most expensive recurring trap in this project is a number quoted without the binary that
produced it: `build/` is shared and git-ignored, `orig/` is git-ignored, and the renderer can
fall back **silently**. This file is the lookup table. If a row is not here, it is not canonical.

Quote the **file name + hash prefix** in every record, and say which renderer produced the
number. `tools/asset_preflight.ps1` / `tools/speed_report.ps1` name both automatically.

## The runner

| artifact | SHA-256 | size | what it is |
|---|---|---|---|
| `build/recomp/tls_runner.exe` | **`7CD3FF41E5521686EDEEAA07060AFF06C541CFBF79A1DB0F9A5B6AC4DAE6C97A`** | 140 014 618 B | **the baseline.** Reproduced byte-for-byte three times: after the AP-BS measurement, after the toolchain recovery, and after the toolchain was copied into this tree. Every AP-BS/AP-BT figure was measured on it |
| `build/recomp/tls_runner.exe` (current) | **`17BFAC112919A6FDEE0E174809E461541FAC704E6F9C3691970E47171E864DF8`** | 140 016 380 B | baseline **+ the three inert instruments** (`TLS_PERF_NOWATCH`, `TLS_PERF_NODIAG`, `TLS_PRESENT_SPLIT`), **landed and gate-verified**: PASS attempt 1 at the unchanged references (`logs_ap/gate_apbt_instr.log`). Reproduce with `git apply logs_ap/apbt_instruments.patch` + `tools/dolrecomp_patches/0001` + GCC 16.2.0, or by building HEAD (the patch is applied in the tree) |

**How to reproduce `7CD3FF41`:** clean tree at `3e99b95f` (AP-BS) or any later commit (nothing under `recomp/` has moved since) + `tools/DolRecomp` carrying
`tools/dolrecomp_patches/0001-inline-guest-memory-fast-path.patch` (`git -C tools/DolRecomp apply`
+ `git apply --check --reverse` returns 0) + `tools/w64devkit` (**GCC 16.2.0**, w64devkit v2.11.0)
+ `python tools/recomp_harness.py build-runner` (459 chunks cached, 472 objects). A different
compiler changes the hash; a different `cpu.h` changes the hash.

## The renderer

| artifact | SHA-256 | size | state |
|---|---|---|---|
| `libtls_aurora_live.dll` | **`6E7D718206E75AF760828B2CFCA0DE40CD3AEDFCAEBB8732F91ECDFB8EB929C3`** | 58 603 459 B | **the gated DLL** (AP-BR). All AP-BS/AP-BT numbers used it. Backup: `logs_ap/dll_backup/libtls_aurora_live.dll.6E7D7182`, and again with its runtime in `logs_ap/dll_backup/aurora_runtime/` |
| `libtls_aurora_live.dll` (rebuilt) | `2105601B3EDF0CB73844E18D9499A40D5C06F61B7379EBD9599EDCCA6417F0D3` | 58 605 667 B | **the current fork state rebuilt** (`ninja`, 355 steps): it does NOT reproduce `6E7D7182` because the fork carries 15+ modified files, but it **PASSes the gate attempt 1 at the unchanged references** (`logs_ap/gate_dll_rebuild.log`), so the difference is picture-neutral. Stage 2 starts here; the gated `6E7D7182` stays backed up as the fallback |
| `libtls_aurora_live.dll` | `D3F7E31D0F636C5D864114E5C36EEF20373672DF6B1A3B6E069B4CFC6AD2617B` | 58 849 863 B | **never run.** It was on disk when this session started and it **aborts at guest ~358** (`0xC0000005`, `Buffer mapping Aborted`, `std::terminate`). If the log stops early with an access violation inside the DLL, this is why |

The host loads `G:/Program/aurora-spike/build2/libtls_aurora_live.dll` by **absolute path**
(`recomp/aurora_live_host.c:72`) and honours **`TLS_AURORA_DLL`**, so
`TLS_AURORA_DLL=logs_ap/dll_backup/aurora_runtime/libtls_aurora_live.dll` runs the gated renderer
with no dependency on that folder. **`TLS_AURORA=1` is required to load it at all**; without it the
runner runs the hand-rolled layer and the only evidence is `[Runner] no aurora device` printed at
exit. `TLS_AURORA_PUBLISH=1` is what makes it present.

## The inputs

| artifact | hash | size | state |
|---|---|---|---|
| `orig/main.dol` | SHA-1 **`ed4f97b86dcca0634e9b6ff33e8648f2a779f1c5`** (matches `orig/main.dol.sha1`) | 8 178 976 B | **intact and canonical.** The recompiled chunks come from this file |
| `orig/DATA/` | no hash - a directory | 4.70 GB, 12 913 files | **canonical: extracted by `DolphinTool extract -g`.** Boots, `tools/asset_preflight.ps1` PASSes, and the gate PASSes attempt 1 on it (`logs_ap/gate_apbt_assets.log`). Includes `sys/`. A hand-rolled extraction of the same image (`tools/extract_disc_data.py`) does NOT boot - wrong per-cluster IV, §5i |
| `roms/TheLastStory.iso` | **`A384884F30A6A3DB740EDBC2B6A43D611518FDD6F051A4BF87305ACCF6D84F3B`** (SHA-1 `8695d622…`, CRC32 `930b68b4`) | 8 511 160 320 B | **a faithful dump** - `DolphinTool verify` prints `Problems Found: No`. §5c called it damaged; that was wrong (§5i). Every extraction argument about it must start from Dolphin, not from this repo's reader |

## The gate's references (`tools/invariant.ps1`, unchanged)

| check | value |
|---|---|
| handover frame | **1 680** (`Seq: Game`); anything else (1 380, 660, 780) is a loaded host, not a verdict |
| content frame guest 2 800 | **`54CB46BD379983EDA45B2FBCF60392D8EBF42349109BAECCD33FF6C6744F2AA8`**, luma 38.20, bright >250 0.00 % |
| popup frame guest 3 500 | **`A81F3E35D32232C6CAF2B6AE07DA34203637CD18CFC9F4351128CB91F95372B2`**, luma 89.89, bright >250 1.85 % |
| save created | `savedata.dat` **1 348 992 B** + `banner.bin` **29 344 B** |
| layer escape hatch (`TLS_LAYER=1`) | `B4646917…` / `22B1CE31…` (prefixes as recorded in `tools/invariant.ps1`) |
| PASS attempt | **attempt 1** is part of the evidence; a warm first attempt has landed at handover 1 380 twice |

## Guest fingerprints (400 frames, `TLS_INPUT_SCRIPT=600-612:A`)

| tree | frame 180 | frame 300 | `[StoreWatch]` | DVD reads |
|---|---|---|---|---|
| **good** (pre-event) | `Seq: Boot` | `Seq: Titl`, 516 vtx | **605 564 373** | 142 |
| reconstruction, BE128 (current) | none | none, 0 vtx | 188 032 795 | 39 |
| reconstruction, index-first IV | none | none, 0 vtx | 370 028 889 | 22 |

`tools/asset_preflight.ps1` asserts the first row and fails loudly on the others.

## The field A/B (AP-BT §1, runner `7CD3FF41`, DLL `6E7D7182`)

| arm | field 1 890-2 190 CPU / Gfx / total | fps | frame 2 100 |
|---|---|---|---|
| **aurora** (`TLS_AURORA=1 TLS_AURORA_PUBLISH=1`) | **58.00 / 52.36 / 111.76 ms** | 8.9 | 92.19 / 75.28 / 167.47 ms (6.0 fps) |
| **fallback GX** (`TLS_LAYER=1`, no `TLS_AURORA`) | **48.06 / 6.16 / 55.64 ms** | 18.0 | 77.33 / 7.70 / 85.04 ms (11.8 fps) |

Reproduce the table from the evidence files with
`pwsh tools/speed_report.ps1 -Log logs_ap/perf/eb_A1_aurora.log` (and `eb_B1_layer.log`).
