p = 'AGENTS.md'
s = open(p, encoding='utf-8').read()
start_size = len(s.encode('utf-8'))

cuts = [
    # 1) the clause added this session, compacted
    ('**And the TARGET is excluded too (§27cn 42)**: with the passage as leg 2, from the wall\'s throw at `(135.8,-513.1)` '
     '(84 u at bearing 148 — `drive6`\'s line) the law walks **46.5 u at 49.5 back to the WALL**, legs **1/9**, leg 2 times '
     'out 186.6 u away, end the anchor; `ly=` verified on all 10 000 rows. **Six stick shapes and three target shapes, one '
     'axis: the walk direction is the ARRIVAL state.** Next: a ROUTE that walks him in along 142 or 280 (§27cn 35-42).',
     '**TARGET excluded too (§27cn 42)**: passage as leg 2 → **46.5 u at 49.5 back to the WALL** (legs 1/9, leg 2 times out, '
     'end the anchor); `ly=` verified. **Six stick + three target shapes, one axis: the walk is the ARRIVAL state.** '
     'Next: a ROUTE along 142/280 (§27cn 35-42).'),
    # 2) the runner list
    ('(also `506A7DFA`/`17388FD2`/`4A52C286`/`3C47D520`/`BB19DC40`/`BE13614E`)', '(and 5 earlier builds)'),
    # 3) shave a few more clauses in the same row
    ('`HOLD=300` frees the flipped law at the **ANCHOR**', '`HOLD=300` frees the law at the **ANCHOR**'),
    ('releasing **35 frames** in is back on the wall in 120', '35 frames in is back on the wall in 120'),
    ('`TLS_NAV_WALL_FLIP_RELEASE_STRAIGHT=150` walks **233.0°**', '`RELEASE_STRAIGHT=150` walks **233.0°**'),
    ('`TLS_NAV_HDG_AT_RELEASE=157` parks him on the anchor', '`HDG_AT_RELEASE=157` parks him on the anchor'),
]

for old, new in cuts:
    if old in s:
        s = s.replace(old, new, 1)
    else:
        print('MISSED:', old[:70])

size = len(s.encode('utf-8'))
open(p, 'w', encoding='utf-8', newline='').write(s)
print('bytes: %d -> %d (cap 65244)' % (start_size, size))
