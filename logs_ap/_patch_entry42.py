import io

p = 'DEEPSEEK_HARNESS_HANDOVER.md'
s = open(p, encoding='utf-8').read()

# --- the title line: the target is now excluded too ------------------------------------------------
old_title = ('> 📌 **MESSAGE TO THE NEXT SESSION (2026-11-27, forty-third session entry point — THE HOLD\'S END IS NOW A CLOSED FAMILY: '
             '**SIX STICK SHAPES, ONE AXIS, SIX NEGATIVES**')
new_title = ('> 📌 **MESSAGE TO THE NEXT SESSION (2026-11-27, forty-third session entry point — BOTH NON-PLACE LEVERS ARE NOW CLOSED: '
             '**SIX STICK SHAPES AND THREE TARGET SHAPES, ONE AXIS, NINE NEGATIVES**')
assert old_title in s, 'title not found'
s = s.replace(old_title, new_title, 1)

# --- item 1: read order gains 42 ---------------------------------------------------------------
s = s.replace('Read **§27cn 40** first, then 39 (which way in), 38 (the heading leg) and 37 (the release).',
              'Read **§27cn 42** first, then 40 (the straight walk), 39 (which way in), 38 (the heading leg) and 37 (the release).', 1)

# --- item 5: the place experiment has now been run, and it is the third target shape ---------------
old5_start = '> **5. WHAT TO DO FIRST — the PLACE, and the corpus already gives the two geometries.**'
i = s.index(old5_start)
j = s.index('> **6. THE INSTRUMENTS THAT WORK', i)
new5 = ('> **5. WHAT TO DO FIRST — a ROUTE, not a place switch and not a stick.** The place experiment has now been RUN and it is the '
        '**third target shape** (§27cn 42): with the **passage as leg 2**, from the wall\'s throw (`(135.8,-513.1)`, `d=87.7`, `err -77.0`, '
        'i.e. 84 u at **bearing 148** — `drive6`\'s own line) the law walked **46.5 u at bearing 49.5 BACK TO THE WALL**, jammed seven '
        'times, leg 2 **TIMED OUT at f21 705 from `(0.8,-562.3)` d=186.6**, and ended on the **ANCHOR** (legs **1/9**, passage 42.7, path '
        '3 353.3). **So the target is excluded with the stick**: (a) the passage as the current leg with the release (§37), (b) a heading '
        'leg at 157 (§38) and (c) the passage as leg 2 from the wall (§42) all end on the channel\'s ends, because the target only changes '
        '`err`, the stick only changes the turn, and the displacement stays on 53 / 233. **What is left is the ARRIVAL STATE** — `drive6` '
        'walked 142 because it *arrived* at 142 — so the next experiment is a **ROUTE that walks him into the region along 142 (or 280 '
        'from the east)**, i.e. drive6\'s own prefix/script replayed on this binary (with `ly=` now on the rows), or a rail whose legs are '
        'placed on drive6\'s measured walk so that the passage is crossed rather than approached from the channel. '
        '**Two cautions, both measured**: a rail change is **not prefix-neutral** when the law\'s state depends on the target — the wall\'s '
        'in-place turn runs on `err`, so the facing at the JAM moves and the sweep\'s throw lands elsewhere (§27cn 42 2, control yaw 5.6 '
        'against 30.1) — and a matched landing plus a matched `tb` are **not** a pair (the 2 246-row prefix check is the pair). '
        '**Do NOT re-run** the six wall-end arms, `HOLD=300`, the §34 pair, `nav_place1` or `nav_place2`.\n')
s = s[:i] + new5 + '>\n' + s[j:]

# --- item 6: the two new tools and the ly verification --------------------------------------------
s = s.replace('`_probe_hold300.ps1`, `_probe_relstraight.ps1`. **Three log rules this session earned**',
              '`_probe_hold300.ps1`, `_probe_relstraight.ps1`, **`_probe_place2.ps1`** (the place-first rail, one env, no build). '
              '**`ly=` is verified in the field**: `nav_place2.log` carries it on **all 10 000 rows** with the three values `-1/0/+1`, so '
              '"walk or slide" is readable from a row now. **Three log rules this session earned**', 1)

# --- item 7: the three new rules -----------------------------------------------------------------
s = s.replace('(x) **`-replace` on a source file is a case-insensitive global unless told otherwise**',
              '(x) **A rail change is not prefix-neutral when the law\'s state depends on the target** — the wall turn runs on `err` (lxxxviii). '
              '(xi) **The target is not the walk**: three target shapes, one axis (lxxxix). '
              '(xii) **The walk direction is the arrival state** — drive6 walked 142 because it arrived at 142 (xc). '
              '(xiii) **`-replace` on a source file is a case-insensitive global unless told otherwise**', 1)

# --- item 8: files -------------------------------------------------------------------------------
s = s.replace('`nav_place1.log` (the place-first rail), `nav_rel_ctrl1.log` (the control)',
              '`nav_place1.log` (the void first draw), `nav_place2.log` (the place-first rail — 10 000 rows, `ly=` on every one), '
              '`nav_rel_ctrl1.log` (the control)', 1)
s = s.replace('`_place1_console.txt`; gates', '`_place1_console.txt`, `_place2_console.txt`; gates', 1)
s = s.replace('tools `logs_ap/_passage_approach.py`, `_probe_rel1.ps1`',
              'tools `logs_ap/_passage_approach.py`, `_probe_place2.ps1`, `_probe_rel1.ps1`', 1)

open(p, 'w', encoding='utf-8', newline='').write(s)
print('entry block updated; place2 mentions:', s.count('nav_place2'))
