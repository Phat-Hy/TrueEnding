"""logs_ap/_roadmap_row45.py - append the §27cn 45-47 change-log row to docs/ROADMAP.md (2026-11-27)."""
import io

PATH = "docs/ROADMAP.md"

ROW = (
    "| 2026-11-27 | 6 | **NONE OF THE THREE REMAINING LEVERS MOVES THE FIELD: THE MODEL-MATRIX DUMP DOES NOT OPEN "
    "(§27cn 45), THE RAIL FAMILY REPRODUCES ITS OWN BAD BRANCH TO 0.00 u (§46), AND THE STORY ROUTE FROM THE "
    "CURRENT PREFIX PARKS HIM AT `(9.8,-248.0)` (§47).** `TLS_DUMP_AT_PC` accepts a register as the dump address, "
    "so `GXLoadPosMtxImm` (`0x80618350`) was probed with no build: `r4` comes back **0, 3, 6, 9, 12, 15** (GX "
    "posmtx rows, so the function and the convention are right) from a few call sites into fixed addresses "
    "(`0x80898FD0` r4=3, 591 hits; `0x808B7920` r4=0, 246 hits — the model-root scratch) — but **400 of the 900 "
    "standing-run dumps are not rotation matrices, all 1 400 walking-run dumps are garbage**, and **no matrix "
    "translation is within 6 u of the player** either time (closest 37.1 u). `nav_rdraw1` = leg9e's exact arm: "
    "landing `(-35.9,-40.2)` to the digit, handover 1 680, `nav_freeze` PASS 326.1, 12 000 rows; at f22 040 it is "
    "`(148.3,-551.3)` and at f22 100 `(180.6,-520.4)` — **`pipeA` exactly, worst gap 0.00 u over 200 common "
    "frames** — while the crossing run `leg9e` is 11.97 u away at f22 100; it ends in the **pocket** `(136.2,-564.5)`, "
    "closest passage 42.7. And the 20-entry prefix with the nav **observing only** swings for 536 frames and then "
    "holds **`(9.8,-248.0)` for 4 464 rows** (f14 536-18 999, captures 63.83/63.82 at f16 800/f18 900), so §27l's low "
    "passage is a property of its prefix, not of the `14000-14500:LRIGHT` window. runner `AA57FE31`, no build, no "
    "gate. New tools `_probe_face.ps1`, `_face_scan.py`, `_story_read.py`. |\n"
)

with io.open(PATH, "r", encoding="utf-8", newline="") as f:
    text = f.read()
if not text.endswith("\n"):
    text += "\n"
before = len(text.encode("utf-8"))
out = text + ROW
with io.open(PATH, "w", encoding="utf-8", newline="") as f:
    f.write(out)
print("appended %d B; ROADMAP %d -> %d B" % (len(ROW.encode("utf-8")), before, len(out.encode("utf-8"))))
