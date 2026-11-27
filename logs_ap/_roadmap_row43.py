"""logs_ap/_roadmap_row43.py - append the 43rd session's §6 change-log row to docs/ROADMAP.md (2026-11-27)."""
import io

PATH = "docs/ROADMAP.md"

ROW = (
    "| 2026-11-27 | 6 | **THE PLACE IS NOT THE ARRIVAL STATE \u2014 drive6's OWN LINE AND HAND-BACK POINT "
    "ARE WHERE THE CORRIDOR ALREADY IS (\u00a727cn 43).** The entry point asked for a ROUTE along 142. This "
    "session measured the only coordinate that could do it \u2014 the straight walk out of the release "
    "crosses drive6's 142.1\u00b0 line at **f16 717** `(160.1,-551.1)`, **0.13 u** off it, passage at "
    "**142.6\u00b0** \u2014 and then asked the corpus: **107 of the 235 logs that carry a `[Nav] p=` row "
    "have a frame within 4 u of that point, and their next 60 frames are 240\u00b0 (78) or 60\u00b0 (22), "
    "never 142**; the closest analogue `nav_at6` is at 0.00 u with `lx=+1, mode=0, ly=1` and walks 52.9. "
    "So `RELEASE_STRAIGHT=12` was **not run** \u2014 the corpus predicted it. `ly` is closed (**drive6 "
    "walked**: the legacy law writes `sy=1` with every lateral, 4 989 of 4 992 rows). The mouth ladder is "
    "1 log within 1 u (drive6 0.6), 5 within 5 u, 96 within 6 u \u2014 the corridor passes 5.7 u from it, "
    "so \"within 6\" is the corridor. `_passage_approach.py` divided by the file count: \"4 of 338\" is "
    "**4 of 228**. One arm attempt is VOID (landing `(1900,-280,-320)`, `METAPHOR` at 100 % GPU). Runner "
    "`AA57FE31`, no build, no gate. New tools `_line_scan.py`, `_handback_tally.py`, `_mouth_scan.py`, "
    "`_rel12.py`. |\n"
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
print("last line starts:", out.rstrip("\n").split("\n")[-1][:90])
