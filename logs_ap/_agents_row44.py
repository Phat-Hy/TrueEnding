"""logs_ap/_agents_row44.py - fold §27cn 44 into AGENTS.md's session row, without growing the file.

AGENTS.md is at the cap (65 243 B, 65 235 after the 43rd row), so the row is REPLACED and the replacement
must be no larger than the one it replaces. Prints the byte sizes either side.

Rows added this session: 43 (the place is closed by the corpus) and 44 (the draw reproduces the draw; fc is
yaw mirrored) share ONE row, because the table has no room for two.
"""
import io
import sys

PATH = "AGENTS.md"
MARK = "| **\U0001F195 THE FORTY-THIRD SESSION"

NEW = (
    "| **\U0001F195 THE FORTY-THIRD SESSION (2026-11-27): THE PLACE IS NOT THE ARRIVAL STATE \u2014 AND THE "
    "DRAW REPRODUCES THE DRAW.** `ly` closes \u00a727cn 41: the legacy law writes `sy=1` with every lateral "
    "(4 989 of 4 992 `mode=0` rows), so drive6's 142.1 was a **WALK**. The straight walk crosses drive6's "
    "142.1\u00b0 line at **f16 717** `(160.1,-551.1)`, **0.13 u** off it \u2014 but **107 of 235 logs are within "
    "4 u of that point and walk 240\u00b0 (78) or 60\u00b0 (22), never 142**, so `RELEASE_STRAIGHT=12` was not "
    "run. The **draw** then matched drive6's f14 500 to the digit and left it at **f15 880 by 1.92 u** \u2014 "
    "the third binary/renderer to do it (1.9, 2.1) \u2014 ending on the WALL 52.4 from the passage; `--fps 14` "
    "instead moves the landing 80 u and freezes him. And **`fc` is `yaw` mirrored** (step of `fc+yaw` = 0, "
    "R 0.998), so \u00a727cn 40's two \"facing\" columns were one. runner **`AA57FE31\u2026`**, no build, no "
    "gate. Next: the SEED at f15 880 (\u00a727cn 43-44). |"
)


def main():
    with io.open(PATH, "r", encoding="utf-8", newline="") as f:
        text = f.read()
    before = len(text.encode("utf-8"))
    lines = text.split("\n")
    hit = [i for i, ln in enumerate(lines) if ln.startswith(MARK)]
    if len(hit) != 1:
        print("FAIL: expected one %r line, found %d" % (MARK, len(hit)))
        sys.exit(1)
    i = hit[0]
    old = lines[i]
    lines[i] = NEW
    out = "\n".join(lines)
    after = len(out.encode("utf-8"))
    if after > 65243:
        print("FAIL: %d B is above the 65 243 B cap - trim the row" % after)
        sys.exit(2)
    with io.open(PATH, "w", encoding="utf-8", newline="") as f:
        f.write(out)
    print("row %d replaced" % (i + 1))
    print("old %d chars / %d bytes -> new %d chars / %d bytes"
          % (len(old), len(old.encode("utf-8")), len(NEW), len(NEW.encode("utf-8"))))
    print("AGENTS.md %d -> %d B (cap 65 243)" % (before, after))


main()
