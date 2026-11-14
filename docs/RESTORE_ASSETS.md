# Restoring `orig/` (AP-BT, corrected)

**The gate needs a working `orig/DATA/files` tree. The supported way to build it is Dolphin's own
extractor, which is already on this machine.**

> **Correction (2nd pass, AP-BT §5i).** An earlier version of this file said `roms/TheLastStory.iso`
> was a damaged dump and that no extraction from it would boot. **That was wrong.** `DolphinTool
> verify` reports **no problems** on the image, and `DolphinTool extract` produces a tree that boots,
> preflights and **passes the gate on attempt 1**. The fault was this repo's own extractor (a wrong
> per-cluster IV and some wrong entry sizes), not the disc.

## The ladder (≈2 minutes total, all automated)

```powershell
$dt = 'G:\Program\Dolphin-x64\DolphinTool.exe'

# 1. Is the image good? (reference implementation: it verifies the partition hash tree)
& $dt verify -i roms\TheLastStory.iso
#    expect: "Problems Found: No"   (and a CRC32/SHA-1 line)

# 2. Extract the DATA partition - Dolphin understands ISO, WBFS, RVZ, WIA, GCZ, CISO directly,
#    for the game partition only. ~45 s, 4.7 GB.
& $dt extract -i roms\TheLastStory.iso -o logs_ap\dolphin_data -g
#    writes logs_ap\dolphin_data\DATA\{files,sys,disc,…,cert.bin,h3.bin,ticket.bin,tmd.bin}

# 3. Install it as the asset root
Remove-Item orig\DATA -Recurse -Force -ErrorAction SilentlyContinue
robocopy logs_ap\dolphin_data\DATA orig\DATA /E

# 4. The real test - the guest's own boot fingerprint, ~7 s
pwsh tools\asset_preflight.ps1
#    PASS: frame 180 Seq: Boot | frame 300 Seq: Titl | GX vtx 516 |
#          StoreWatch 605564373 | 142 DVD read lines

# 5. The gate
pwsh tools\invariant.ps1 -Log logs_ap\gate_new.log
#    PASS attempt 1: handover 1680, content 54CB46BD… 38.20, popup A81F3E35… 89.89,
#    save 1348992 / 29344
```

`.wbfs`, `.rvz`, `.wia`, `.gcz` and `.ciso` all work directly at step 1 and 2 - no conversion to ISO
is needed. If you prefer an ISO anyway: `& $dt convert -i game.wbfs -o game.iso -f iso`.

## What is already canonical, so you do not need it

| file | state |
|---|---|
| `orig/main.dol` | **intact**, SHA-1 `ed4f97b8…` (matches `orig/main.dol.sha1`) |
| `orig/DATA` | restored from DolphinTool (12 913 files / 4.69 GB, includes `sys/`) - **working** |
| recompiled chunks, runner, DLL, compiler | in place; reproducible (`docs/CANONICAL_HASHES.md`) |

## Where the alternative extractor fits (and does not)

`tools/extract_disc_data.py` is kept as a **forensic reader** for the partition table and the FST -
useful for diagnosis, and it is what found the image's non-standard *offset* fields. **Its file
bytes must not be trusted**: its per-cluster IV differs from Dolphin's in the first 16 bytes of every
cluster (701 bytes of `boot.pk`), which is enough to break the guest's decompression, and it misparses
the sizes of ~17 entries. `--validate` therefore does **not** mean "is this image good" - use
`DolphinTool verify` for that.

## If the preflight fails

Report the two lines it prints (the fingerprint and the last `[TLS DVD] read`) rather than
re-extracting: with Dolphin's tree the expected readings are exactly the ones in step 4, so any
deviation is a real finding about the runner or the tree.

## What NOT to do

* Do not run the gate before step 4 passes - a FAIL there is about the tree, not the picture.
* Do not hand-roll an extractor for a format Dolphin already reads.
* Do not delete `orig/main.dol` while replacing the tree; it is the canonical DOL.
