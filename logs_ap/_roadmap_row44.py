"""logs_ap/_roadmap_row44.py - append the §27cn 44 change-log row to docs/ROADMAP.md (2026-11-27)."""
import io

PATH = "docs/ROADMAP.md"

ROW = (
    "| 2026-11-27 | 6 | **THE DRAW REPRODUCES THE DRAW: drive6's OWN FAMILY LEAVES IT AT **f15 880 BY "
    "1.92 u** ON A THIRD BINARY/RENDERER, SO THE CROSSING IS A HOST-SET SEED AND NOT A COIN (§27cn 44).** "
    "`nav_mdraw1` = drive6's exact script, legacy law, per-frame rows: landing **f14 500 `(3.6,21.1)` to the "
    "digit**, handover 1 680, `nav_freeze` PASS 579.5, 6 500 rows — then identical at f15 760, **1.92 u at "
    "f15 880** (the two earlier replays: 1.9 and 2.1), 2.77 u at f16 000, 45.6 u at f17 500, ending on the "
    "**WALL** `(160.4,-481.1)`, closest passage **52.4**, no crossing. The seed is **sub-print at f15 760** "
    "and f15 880 is the first frame it shows. **`--fps 14` cannot test it**: the landing moves to "
    "`(-35.9,-40.2)` (80 u) and the character **freezes** with `lx` flipping. And **`fc` is `yaw` mirrored** "
    "(step of `fc+yaw` = 0.00 at the median, R 0.998), so §27cn 40's \"two facing columns\" were one. The "
    "bearing is common too: **119 of 228 logs** walk 142 for a run after stale-`hd` samples are dropped. "
    "runner `AA57FE31`, no build, no gate. New tools `_probe_draw.ps1`, `_draw_read.py`, `_d6_cmp.py`, "
    "`_bearing_scan.py`, `_fc_vs_yaw.py`, `_probe_fork.ps1`. |\n"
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
