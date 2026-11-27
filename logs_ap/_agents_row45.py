"""logs_ap/_agents_row45.py - fold §27cn 45-47 into AGENTS.md's session row, without growing the file."""
import io
import sys

PATH = "AGENTS.md"
MARK = "| **\U0001F195 THE FORTY-THIRD SESSION"

NEW = (
    "| **\U0001F195 THE FORTY-THIRD SESSION (2026-11-27): THE PLACE IS NOT THE ARRIVAL STATE, AND BOTH DRAW "
    "FAMILIES REPRODUCE THEMSELVES.** `ly` closes \u00a727cn 41: the legacy law writes `sy=1` with every "
    "lateral, so drive6's 142.1 was a **WALK**. Its line is reachable \u2014 **107 of 235 logs are within 4 u "
    "of the hand-back point and walk 240\u00b0 (78) or 60\u00b0 (22), never 142** \u2014 so "
    "`RELEASE_STRAIGHT=12` was not run. A **draw** then matched drive6's landing to the digit and left it at "
    "**f15 880 by 1.92 u** (3rd binary); leg9e's rail arm is **`pipeA` to 0.00 u over 200 frames**, leaving "
    "the crossing run at **f22 100 by 11.97 u** \u2014 a draw reproduces the draw. **`fc` is `yaw` mirrored** "
    "(R 0.998), so 27cn 40's two facing columns were one; `--fps 14` freezes the boot; the model-matrix dump "
    "reaches registers, not content; the story route parks him at `(9.8,-248.0)` for 4 464 rows. runner "
    "**`AA57FE31\u2026`**, no build, no gate. Next: a settable seed lever (\u00a727cn 43-47). |"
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
    print("old %d chars / %d bytes -> new %d chars / %d bytes"
          % (len(old), len(old.encode("utf-8")), len(NEW), len(NEW.encode("utf-8"))))
    print("AGENTS.md %d -> %d B (cap 65 243)" % (before, after))
    if after > 65243:
        print("FAIL: %d B is above the cap - trim the row" % after)
        sys.exit(2)
    with io.open(PATH, "w", encoding="utf-8", newline="") as f:
        f.write(out)
    print("row %d replaced" % (i + 1))


main()
