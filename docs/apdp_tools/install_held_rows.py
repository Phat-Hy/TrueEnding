"""AP-DP: install the two held rows and record WHY each was held, in both manifest copies.

port/native/manifest.tsv is what the runner is generated from; build/manifest_full.tsv is the
assembly source the batch scripts read. They are kept identical row for row, so both get the edit.
"""
import pathlib

ROOT = pathlib.Path(__file__).resolve().parent.parent
NOTE_QUAD = ('   # ACCEPTED (AP-DP): the region\'s counted-loop INNER LEADER 0x800751C0 was charged '
             'at the label (3 cycles on EVERY iteration) where the chunk\'s helper (0x800751B4..'
             '0x800751C8) charges the whole body once at its head - so the body reached the suspend '
             'test at 0x80075308 at -258 where the original reached it at -252 and handed the loop '
             'head over where the original continued (18 stores vs 37 at 0x80898F30). The inline '
             'cost now rides the EDGE 0x800751B0 -> 0x800751C0 (port_split_bl.py downcount_edges / '
             'port_emit_pieces.py EDGE). 2 100-frame check: 0 differing bytes, 0 wrong drain.')
NOTE_GAUGE = ('   # ACCEPTED (AP-DP): the in-block call 0x800A1898 -> 0x800A1934 SUSPENDED without '
              'writing lr, and tls_native_guest_call_yield left the probe\'s sentinel (0x8FFFFFFC) '
              'in ctx->lr; the original\'s exit left the site\'s continuation 0x800A189C. The helper '
              'now restores saved_lr whenever the callee left the sentinel (host_runner.c). '
              '2 100-frame check: 0 wrong lr.')


def fix(path, pc, note):
    p = ROOT / path
    lines = p.read_text(encoding='utf-8').splitlines()
    out, hit = [], 0
    for line in lines:
        if line.lstrip('#').startswith(pc + '\t'):
            hit += 1
            body = line.lstrip('#')
            body = body.split('   # HELD (AP-DO):')[0]
            out.append(body + note)
        else:
            out.append(line)
    assert hit == 1, (path, pc, hit)
    p.write_text('\n'.join(out) + '\n', encoding='utf-8')
    print('%s: %s installed' % (path, pc))


for m in ('port/native/manifest.tsv', 'build/manifest_full.tsv'):
    fix(m, '0x80074FA4', NOTE_QUAD)
    fix(m, '0x800A1340', NOTE_GAUGE)
