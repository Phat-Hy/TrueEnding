"""AP-DP: hold the two rows again, with the reason (the gate's popup frame moves), in both lists.

The rows' mechanisms are FIXED and proven (0 wrong pc/lr/stores/drain/register over 77 327 353 piece
calls at the gate), but with them installed the gate reads popup BB30B25B / luma 89.88 on all three
attempts where the recorded reference is A81F3E35 / 89.89 - while frame 2800, the handover, the save
and every native counter are unchanged. The reference is the acceptance datum, so the rows come back
out until that is explained; the accepted state is the 1 717-row set.
"""
import pathlib

ROOT = pathlib.Path(__file__).resolve().parent.parent
NOTES = {
    '0x80074FA4': ('   # FIXED, HELD (AP-DP): the region\'s counted-loop INNER LEADER 0x800751C0 was '
                   'charged at the label (3 cycles EVERY iteration) where the chunk\'s helper '
                   '(0x800751B4..0x800751C8) charges the whole body once at its head, so the body '
                   'reached 0x80075308 at -258 where the original reached it at -252 and handed the '
                   'loop head over (18 stores vs 37). The cost now rides the EDGE 0x800751B0 -> '
                   '0x800751C0. INSTALLING IT MOVES THE GATE\'S POPUP FRAME (BB30B25B / luma 89.88 '
                   'against the reference A81F3E35 / 89.89, all three attempts) while frame 2800 '
                   '(54CB46BD), the handover (1 680) and the save are unchanged - see AP-DP.'),
    '0x800A1340': ('   # FIXED, HELD (AP-DP): the in-block call 0x800A1898 -> 0x800A1934 SUSPENDED '
                   'without writing lr and tls_native_guest_call_yield left the probe\'s sentinel '
                   '(0x8FFFFFFC) in ctx->lr where the original\'s exit left the site\'s continuation '
                   '0x800A189C; the helper now restores saved_lr. INSTALLING IT MOVES THE GATE\'S '
                   'POPUP FRAME (BB30B25B) with every other reference unchanged - see AP-DP.'),
}


def hold(path):
    p = ROOT / path
    out, hits = [], {k: 0 for k in NOTES}
    for line in p.read_text(encoding='utf-8').splitlines():
        key = None
        for k in NOTES:
            if line.lstrip('#').startswith(k + '\t'):
                key = k
        if key is None:
            out.append(line)
            continue
        hits[key] += 1
        base = line.lstrip('#').split('   # FIXED')[0].split('   # ACCEPTED')[0]
        base = base.split('   # HELD')[0]
        out.append('#' + base + NOTES[key])
    assert all(v == 1 for v in hits.values()), hits
    p.write_text('\n'.join(out) + '\n', encoding='utf-8')
    print(path, 'held', hits)


for m in ('port/native/manifest.tsv', 'build/manifest_full.tsv'):
    hold(m)
