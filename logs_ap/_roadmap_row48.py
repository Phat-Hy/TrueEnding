"""logs_ap/_roadmap_row48.py - append the §27cn 48-50 change-log row to docs/ROADMAP.md (2026-11-27)."""
import io

PATH = "docs/ROADMAP.md"

ROW = (
    "| 2026-11-27 | 6 | **THE FACING IS STILL UNREAD, BUT THE TRANSITION CHAIN NOW HAS AN ADDRESS: the model matrices are "
    "readable (1 343 of 1 400 at f15 000) and none of 797 tracks the player; the event-end issuer runs once at f3 263 "
    "and the other seven never do; and the 0x19D check gates a neighbour, not the event end (§27cn 48-50).** "
    "`TLS_DUMP_AT_PC` at `GXLoadPosMtxImm` is sound once read **big-endian** (guest memory is PowerPC; §27cn 45's "
    "\"garbage\" was a `<12f` decode and is withdrawn) — but with a 15 000-hit batch over f15 000-15 008, no address is "
    "within 1 u / 20 deg of the player's own displacement (best 3.59 u at 49 deg), and the one whose heading sat 1.1 deg "
    "from `hd` rotates 7 deg/frame. So the hero's model root is not among these loads. Separately, of the nine "
    "transition issuers only **`fn_8047F994` runs — once, at f3 263** (`r3=0x8115F080 r4=1 r5=0`), the other seven never "
    "in 15 000 frames; and its call site `0x8053EE38` shows **`cmpwi r0, 413` (0x19D) at 0x8053EDE4 gating `0x80483714`, "
    "with the event end called unconditionally afterwards**, so §27ba's \"event end (id 0x19D)\" is corrected. Next: "
    "`this+0x190` at f3 263. runner `AA57FE31`, no build, no gate. |\n"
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
