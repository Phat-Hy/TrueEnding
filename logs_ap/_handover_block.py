"""logs_ap/_handover_block.py - replace the dossier's entry block with the final §27cn 43-52 message."""
import io

PATH = "DEEPSEEK_HARNESS_HANDOVER.md"

BLOCK = """\
> 📌 **MESSAGE TO THE NEXT SESSION (2026-11-27, forty-fourth session entry point — BOTH LEVERS ARE CLOSED BY MEASUREMENT AND NEITHER WAS THE AUTOPILOT'S FAULT: the place is where the corridor already is, both input families reproduce their own branch, the facing is unread on two instruments, and **the field's own script never asks for a map change**. What is left is MAP DATA, not another walk.)**
>
> **1. STATE.** Runner **`AA57FE31…`** / DLL **`5ABF3930…`**, unchanged — **no source was touched this session, so no build and no gate is owed**; `mission_check` PASS, tracked tree clean, no `tls_runner` alive, every arm inert. **`AGENTS.md` is at 65 182 B, a row from the cap: REPLACE text, never append** (its six superseded 2026-11-16 binary rows, lines 27-32, are the obvious fold — they are history and `docs/CANONICAL_HASHES.md` owns them). **`G:\\Program\\dsh-data` was cleaned: 10 dead session snapshots, 9 590 MB, via `clean-dsh-temp.ps1 -AgeDays 1`; `home` (sessions, attachments) was left alone.** Read **§27cn 52** first, then 51, 49-50, 46, 44, 43.
>
> **2. WHAT THE SESSION SETTLED, in six lines.**
> (i) **`ly` is a WALK** — the legacy law writes `sy=1` with every lateral (4 989 of 4 992 `mode=0` rows), so drive6's 142.1 was a walk, not a slide (§43).
> (ii) **The place is not the arrival state** — 107 of the 235 logs with a `[Nav]` row sit within 4 u of drive6's hand-back point, and their next 60 frames go **240° (78) or 60° (22), never 142** (§43).
> (iii) **A draw reproduces the draw** — drive6's family leaves it at **f15 880 by 1.92 u** on a third binary/renderer, and leg9e's rail arm is **`pipeA` to 0.00 u over 200 common frames**, leaving the crossing run at **f22 100 by 11.97 u** (§44, §46).
> (iv) **`fc` is `yaw` mirrored** — the per-frame step of `fc + yaw` is **0.00° at the median** (R 0.998, 91.6 % within ±5°), so §27cn 40's "two independent facing columns" were one instrument (§44).
> (v) **The facing is unread on two instruments** — the GX model matrices ARE readable (**1 343 of 1 400** at f15 000, once the dumps are read **big-endian**; §45's "garbage" was a `<12f` decode and is withdrawn), but of **797 addresses** none tracks the player's displacement (best 3.59 u, 49.1°) (§48).
> (vi) **The field never asks for a transition** — the event-end issuer `fn_8047F994` runs **once, at f3 263**, with `r5 = 0x191` and `this+0x190 = 0x191` (**401**), not the **413 (0x19D)** the engine compares four instructions above it, and **no scenario-command-2 handler runs in 6 500 driven frames** (§49-52).
>
> **3. WHAT TO DO FIRST — READ THE MAP DATA; do not run another walk.** Three independent statements now say the field's own script asks for nothing: no command-2 record in its 63-command container (§27ba), event 401 rather than 413 (§51), no command-2 handler dispatched over 6 500 driven frames (§52). So the next deliverable is **data-side**: find the **scenario command 2** record — the opcode §5z 27j identified as the map transition — in the map/scenario data, **name the container that holds it**, and state **what state the field must be in for that container to run**. Tools: `tools/scen_script.py` (decode a container from a memory dump), `scen_entries.py`, `scen_pool.py`, `scen_check.py`, `scen_world.py`, and `dol_static.py` / `dol_xref.py` / `dol_callers.py` for the engine side. The fallback, if this map's data has no command 2, is the **death/reload issuer `fn_80336C8C`** — the only remaining path that does not need a gimmick this field lacks.
>
> **4. DO NOT.** Re-run `RELEASE_STRAIGHT=12`, the six wall-end arms, `HOLD=300`, `nav_place1`/`nav_place2`, another drive6 draw, another rail draw, `--fps 14` as a seed lever, or another "aim the walk" shape: each is measured or predicted, and §27cn 43-52 say why. And do not quote a walk without its **driven** frames — §49's "15 000 frames" drove 500, and that weaker claim was caught only on re-measurement.
>
> **5. THE INSTRUMENTS THAT WORK.** Corpus: `logs_ap/_passage_approach.py` (arrival scan, corrected denominator), `_line_scan.py`, `_handback_tally.py`, `_mouth_scan.py`, `_bearing_scan.py`, `_fc_vs_yaw.py`. Motion: `_d6_cmp.py`, `_draw_read.py`, `_track_scan.py`. Matrices: `_face_scan.py`, `_scratch_scan.py`, `_evid_scan.py`. Drivers: `_probe_draw.ps1` (`-Family drive6|rail`, `-Extra`), `_probe_fork.ps1`, `_probe_face.ps1`, `_probe_scratch.ps1`, `_probe_evid.ps1`. **Dumps are big-endian.** `TLS_DUMP_AT_PC` takes a **register** (`r3`..`r9` only) and prints `lr`, which is what turns a function into a call site; `TLS_MEM_DUMP_BIN` is the absolute-address path and is **frame-boundary only** (a transient buffer reads as garbage there).
>
> **6. RULES THIS SESSION ADDED (§27cn 43-52).** (xci) A point the corridor passes through is not a place. (xcii) A 60-frame window that spans a turn is not a walk direction. (xciii) A line has no place on it. (xciv) `ly` closes a question the source already answered. (xcv) A run that lands off-canonic is void even when the guest reached `Seq: Game`. (xcvi) A denominator is part of the measurement. (xcvii) A divergence that crosses the print threshold at the same frame in every configuration is seeded outside all of them — "more draws" is not a plan. (xcviii) A column whose step is the negative of another's is not a second column. (xcix) A stale `hd` inflates a bearing census. (c) A pacing lever that moves the landing cannot be tested as a seed lever. (ci) A shape test that fails on every sample is a reader bug until proven otherwise. (cii) A validated instrument is validated at an address, not a class. (ciii) A standing character may not be in the load set. (civ) Guest memory is BIG-endian. (cvi) Proximity is not identity, and neither is one frame's heading. (cvii) A motion test needs a baseline larger than its noise. (cviii) A negative about a class needs the class enumerated. (cix) A probe that prints only on a hit needs its own arming proof. (cx) A "transition issuer" can be the neighbour of the comparison that names it. (cxi) `lr` at a hit names the call site. (cxii) An id in a comparison is not the id in the data. (cxiii) A register the dump cannot reach can be recovered at the function's entry. (cxiv) A dispatch negative must state the DRIVEN frames. (cxv) A multi-PC probe needs a control and a max that cannot be flooded.
>
> **7. FILES.** Logs: `nav_mdraw1.log`, `nav_rdraw1.log`, `nav_relstraight12.log` (void), `nav_story1.log`, `nav_fork14.log` (frozen), `nav_face1/2/3/5/6.log`, `nav_scratch1.log`, `nav_evid1.log`, `nav_trans1/2.log`; per-section tool and dump lists are in §27cn 43-52. Runner `AA57FE31`, DLL `5ABF3930`.
"""

with io.open(PATH, "r", encoding="utf-8", newline="") as f:
    lines = f.read().split("\n")

first, last = 5, 21            # 0-based: line 6 .. line 22 (1-based)
assert lines[first].startswith("> \U0001F4CC **MESSAGE TO THE NEXT SESSION (2026-11-27, forty-fourth")
assert lines[last].startswith("> **8. FILES.**")
old_bytes = len("\n".join(lines[first:last + 1]).encode("utf-8"))
new = BLOCK.rstrip("\n").split("\n")
lines[first:last + 1] = new
out = "\n".join(lines)
with io.open(PATH, "w", encoding="utf-8", newline="") as f:
    f.write(out)
print("replaced lines %d-%d (%d B) with %d B" % (
    first + 1, last + 1, old_bytes, len("\n".join(new).encode("utf-8"))))
print("DEEPSEEK_HARNESS_HANDOVER.md now %d B" % len(out.encode("utf-8")))
