# Restoring `orig/` (AP-BT)

**The one-line answer: the gate needs a good `orig/DATA/files` tree. A disc image is only one way
to get it — an extracted tree copied from another machine is equivalent and cheaper.**

The image in `roms/` is a **damaged dump** (17 corrupt FST entries, 20.43 GiB of claimed file sizes
on a 7.93 GiB disc, two header fields wrong). Nothing extracted from it boots, and that is not a
bug in `tools/extract_disc_data.py`: Track A's independent extractor agrees with it byte for byte on
every file the boot reads. See `DEEPSEEK_HARNESS_HANDOVER.md` §5c.

## What is already canonical, so you do not need it

| file | state |
|---|---|
| `orig/main.dol` | **intact**, SHA-1 `ed4f97b8…` (matches `orig/main.dol.sha1`). Keep it even if a new image's DOL differs |
| recompiled chunks | built from that DOL; unchanged |
| the runner, the DLL, the compiler | in place, reproducible (`docs/CANONICAL_HASHES.md`) |

## The three ways to get the tree, cheapest first

1. **Another machine** — if the pre-event `orig/DATA/files` exists on any other disk or backup,
   copy it. That is exactly what this tree had before it was deleted, and it needs no image.
2. **Your own disc, dumped** — CleanRip on a Wii (or any verified dumper) → an ISO. The project can
   only use a dump of a disc you own.
3. Nothing else — do not use a rebuilt/repacked image; this session's failure is exactly that class.

## The ladder (each rung names its own verdict)

```powershell
# 0. optional: free ~10.6 GB first (dry run, then -Apply)
pwsh tools\cleanup_disk.ps1 [-Apply]

# 1. IF you have an image: judge it in ~10 s, no extraction, no build
python tools\extract_disc_data.py --validate <image.iso>
#    GOOD, on a retail dump, looks like:
#      offset unit chosen: x1 (bytes, retail layout)
#      sanity: 12906 files, claimed total 5.x GB on a 7993 MB plaintext region, 0 out of range,
#              0 run past the end, 0 cannot be described by the FST, 0 non-printable names, 0 empty names
#      sanity verdict: PASS
#      exit 0
#    THIS image prints: "offset unit chosen: x4", 1 out of range, 2 run past the end,
#    2 undescribable, 13 non-printable, 4 empty -> FAIL, exit 1.

# 2. extract (≈76 s, 5.3 GB) - or skip if you copied a tree
python tools\extract_disc_data.py
#    self-check: "SELF-CHECK filesystem.pkh = 755268 (expect 755268): PASS"

# 3. THE REAL TEST, ~7 s - the guest's own boot fingerprint
pwsh tools\asset_preflight.ps1
#    PASS looks like: frame 180 Seq: Boot | frame 300 Seq: Titl | GX vtx > 0 |
#                     StoreWatch >= 500000000 | >= 120 DVD read lines

# 4. only after step 3 PASSES
pwsh tools\invariant.ps1 -Log logs_ap\gate_new.log
#    expect: PASS attempt 1, handover 1680, content 54CB46BD…, popup A81F3E35…, save 1348992 / 29344
```

If the tree lives somewhere else, point the runner at it instead of copying 5 GB:

```powershell
$env:TLS_ASSET_ROOT = 'D:\somewhere\DATA\files'   # the directory that contains pack/, preload/, data/…
pwsh tools\asset_preflight.ps1
```

## If step 1 PASSES but step 3 FAILS

Then the image is good and **the extractor has a bug** - that is new information, and the fix is
narrow: step 3 prints the exact fingerprint, and `tools\asset_preflight.ps1` + the `[TLS DVD] read`
trace in its log name the last file read before the stall. Report those two lines rather than
re-extracting blind.

## What NOT to do

* Do not run the gate before step 3 passes: a FAIL there is about the asset tree, not the picture,
  and it costs 5-12 minutes per attempt.
* Do not "verify" a suspect image by extracting it again - judge it with `--validate`.
* Do not delete `orig/main.dol` while replacing the tree; it is the canonical DOL.
