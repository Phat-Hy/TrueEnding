"""logs_ap/_roadmap_row51.py - append the §27cn 51-52 change-log row to docs/ROADMAP.md (2026-11-27)."""
import io

PATH = "docs/ROADMAP.md"

ROW = (
    "| 2026-11-27 | 6 | **THE TRANSITION CHAIN IS CLOSED FROM THE DATA SIDE: the field's event is 401 not 413, and across "
    "6 500 driven frames no scenario-command-2 handler ever runs (§27cn 51-52).** At the event-end site the object holds "
    "**`this+0x190` = 0x191 (401)** and the function is called with **`r5 = 0x191`**, so the compare at 0x8053EDE4 "
    "(`cmpwi r0, 413`) is false, `0x80483714` runs and the event end runs — 413 is an id the engine tests and the field "
    "never holds. Then 21 000 frames of drive6's arm with the eight enumerated issuers at **max 64** and the "
    "known-firing event end as the **arming control** gives **exactly one hit**, `fn_8047F994` at f3 263: the other "
    "seven never run over ~6 500 **driven** frames, **`fn_8039D3E0` (scenario command 2) included**. With §27ba's "
    "container decode (63 commands, no transition command) that is three independent statements that **the field never "
    "asks for a map change** — so phase 6's blocker is scenario data, not the autopilot and not the picture. New tools "
    "`_probe_evid.ps1`, `_evid_scan.py`. runner `AA57FE31`, no build, no gate. |\n"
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
