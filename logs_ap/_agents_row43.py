"""logs_ap/_agents_row43.py - replace AGENTS.md's session row with the 43rd session's (2026-11-27).

AGENTS.md is at the 65 243 B cap, so the row must be REPLACED, never appended, and the replacement must
not grow the file.  This does the replacement on the `🆕 THE FORTY-SECOND SESSION` line and prints the
byte sizes before/after so the cap can be checked in the same step.
"""
import io
import sys

PATH = "AGENTS.md"
MARK = "| **\U0001F195 THE FORTY-SECOND SESSION"

NEW = (
    "| **\U0001F195 THE FORTY-THIRD SESSION (2026-11-27): THE PLACE IS NOT THE ARRIVAL STATE \u2014 "
    "drive6's OWN LINE AND HAND-BACK POINT ARE WHERE THE CORRIDOR ALREADY IS.** `ly` closes \u00a727cn 41 "
    "from source and rows: the legacy law writes `sy=1` with every lateral (4 989 of 4 992 `mode=0` "
    "`lx\u22600` rows), so drive6's 142.1 was a **WALK**. The straight walk crosses drive6's 142.1\u00b0 "
    "line at **f16 717** `(160.1,-551.1)`, **0.13 u** off it, passage at **142.6\u00b0** \u2014 the arm "
    "was `RELEASE_STRAIGHT=12`. **The corpus killed it offline: 107 of 235 logs have a frame within 4 u of "
    "that point and walk 240\u00b0 (78) or 60\u00b0 (22) from it, never 142**; `nav_at6` is at **0.00 u** "
    "with `lx=+1, mode=0, ly=1` and walks **52.9**. Mouth: 5 logs within 5 u, drive6 alone within 1 u \u2014 "
    "the corridor passes 5.7 u from it. One attempt was **VOID** (landing `(1900,-280,-320)`, a game "
    "pegging the card); `_passage_approach.py`'s \"4 of 338\" is **4 of 228**. Runner `AA57FE31`, no build, "
    "no gate. Next: a DRAW with per-frame rows (\u00a727cn 43). |"
)


def main():
    with io.open(PATH, "r", encoding="utf-8", newline="") as f:
        text = f.read()
    before = len(text.encode("utf-8"))
    lines = text.split("\n")
    hit = [i for i, ln in enumerate(lines) if ln.startswith(MARK)]
    if len(hit) != 1:
        print("FAIL: expected exactly one %r line, found %d" % (MARK, len(hit)))
        sys.exit(1)
    i = hit[0]
    old = lines[i]
    lines[i] = NEW
    out = "\n".join(lines)
    after = len(out.encode("utf-8"))
    if after > before:
        print("FAIL: the replacement grows the file (%d -> %d B); trim the row" % (before, after))
        sys.exit(2)
    if not out.endswith("\n") and text.endswith("\n"):
        out += "\n"
    with io.open(PATH, "w", encoding="utf-8", newline="") as f:
        f.write(out)
    print("row %d replaced" % (i + 1))
    print("old row %d chars / %d bytes" % (len(old), len(old.encode("utf-8"))))
    print("new row %d chars / %d bytes" % (len(NEW), len(NEW.encode("utf-8"))))
    print("AGENTS.md %d -> %d B (cap 65 536, the session block is 65 243)" % (before, after))
    if after > 65243:
        print("WARN: above the previous size - check the cap note in the block")


main()
