"""AP-CF: which already-accepted rows were planned by the TRUNCATED region walk?

    python docs/apdz_tools/bclr_audit.py [--verbose]

`region_of` used to end a region at ANY `bclr`, including the conditional forms (`beqlr`/`bnelr`/
`bgtlr`/...), so the fall-through path behind such a return was never part of the plan - and a body
emitted from that plan runs off the end of a non-void function when the condition is FALSE. Two rows
in the AP-CF batch were emitted that way and the first 900-frame instrumented run caught both
(__fill_mem 4 [NativeCheck] lines, memcpy 23).

The walk is fixed. This tool answers the question the fix raises: does any row that is ALREADY in the
manifest, and has already passed a gate, depend on the old rule? For each row it walks the region
twice - `COND_BCLR_FALLTHROUGH = True` and `False` - and reports every row whose reachable instruction
set, exits or yields differ. A row that differs has a plan the old rule truncated, so its BODY has to
be accounted for, and there are exactly two ways:

  * an EMITTER-WRITTEN body (`emitted`) - re-emit it under the fixed walk; the AP-CF batch did that
    for __fill_mem and memcmp, whose bodies the 900-frame check had already proved wrong;
  * a HAND-WRITTEN body (`hand`) - it was written from the disassembly, not from the plan, so it has
    to be READ. AP-CF read all 13 and each renders the conditional return WITH its fall-through (two
    of them already carried AP-DT/AP-DU notes about those very compares); they are listed in VERIFIED
    below with that reason.

Exit code 0 = every bclr-sensitive row is accounted for (emitted, or read and in VERIFIED); 1 = a row
that nobody has accounted for, which is the one thing that needs a human. A NEW sensitive row is what
this tool exists to catch, so the exit code stays meaningful instead of always being 1.
"""
import sys
import pathlib

ROOT = pathlib.Path(__file__).resolve().parent.parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
import port_split_bl as P

# Row pc -> why its HAND-WRITTEN body is sound despite the plan the old rule truncated.
VERIFIED = {
    0x800763C0: 'renders `beqlr` then the tail call (AP-DT CR0 notes)',
    0x800763FC: 'renders both `bclr 12,2` returns and the tail (AP-DT/AP-DU)',
    0x80083E10: 'renders `bltlr` then the record scan',
    0x80094E2C: 'renders `beqlr` then both store loops',
    0x800A05AC: 'renders the `bgelr` bound check then the scan (the AP-CJ pilot)',
    0x800B3F40: 'renders `bnelr` then the five-level clear',
    0x800BC438: 'renders the `beqlr` on the null handle then the second store',
    0x800BDB40: 'renders `bnelr` then the default-id store',
    0x801F04FC: 'renders `blelr` then the keyframe scan',
    0x804707D4: 'renders `beqlr` on n <= 0 then the align loop',
    0x80473F50: 'renders the two `beqlr` state tests',
    0x80490EA0: 'renders `beqlr` then the tail call',
    0x80695AD0: 'renders the three `bnelr` tests then zero',
}

verbose = '--verbose' in sys.argv

chunks = P.Chunks()
funcs = P.parse_symbols()
rows = sorted(P.manifest_pcs())
names = {}
for addr in sorted(funcs):
    f = funcs[addr]
    names[addr] = f['name']

def owner(pc):
    best = None
    for addr in sorted(funcs):
        f = funcs[addr]
        if f['addr'] <= pc < f['end']:
            best = f
    return best

changed = []
same = 0
skipped = 0
NATIVE = ROOT / 'port' / 'native'


def body_kind(pc):
    """`emitted` when the body carries the emitter's stamp, `hand` otherwise (AP-DG rule)."""
    p = NATIVE / ('fn_%08X.c' % pc)
    if not p.exists():
        return 'none'
    head = p.read_text(encoding='utf-8', errors='replace')[:400]
    return 'emitted' if 'EMITTED by tools/port_emit_pieces.py' in head else 'hand'


for pc in rows:
    P.COND_BCLR_FALLTHROUGH = True
    new = P.region_of(chunks, pc)
    P.COND_BCLR_FALLTHROUGH = False
    old = P.region_of(chunks, pc)
    P.COND_BCLR_FALLTHROUGH = True
    nm, ne, nc, ny, nbad = new
    om, oe, oc, oy, obad = old
    if nbad or obad:
        skipped += 1
        continue
    if nm == om and ne == oe and ny == oy:
        same += 1
        continue
    f = owner(pc)
    changed.append((pc, f['name'] if f else '?', len(om), len(nm), len(oe), len(ne),
                    len(oy), len(ny), body_kind(pc)))

print('rows audited: %d   identical under both rules: %d   region refusals: %d   DIFFER: %d'
      % (len(rows), same, skipped, len(changed)))
if changed:
    print('%-10s %-30s %6s %6s %6s %6s %6s %6s %s' %
          ('pc', 'function', 'oldins', 'newins', 'oldexit', 'newexit', 'oldyld', 'newyld', 'body'))
    for pc, name, oi, ni, oe, ne, oy, ny, kind in changed:
        print('%08X %-30.30s %6d %6d %6d %6d %6d %6d %s' % (pc, name, oi, ni, oe, ne, oy, ny, kind))
        if verbose:
            for a in sorted(set(m[0] for m in new) - set(m[0] for m in old))[:8]:
                ins = [x for x in new if x[0] == a]
                print('      + %08X  %s %s' % (a, ins[0][1], ins[0][2]))
    n_em = sum(1 for c in changed if c[8] == 'emitted')
    n_hd = sum(1 for c in changed if c[8] == 'hand')
    unread = [c for c in changed if c[8] == 'hand' and c[0] not in VERIFIED]
    print('\n%d row(s) have an EMITTED body (re-emit it under the fixed walk if it predates AP-CF);\n'
          '%d have a HAND-WRITTEN body, %d of them read and recorded in VERIFIED, %d NOT accounted for.'
          % (n_em, n_hd, n_hd - len(unread), len(unread)))
    for pc, name, *_ in unread:
        print('  UNACCOUNTED  %08X %s' % (pc, name))
else:
    print('no accepted row depends on the truncated rule')
# 1 only when something is unaccounted for: an emitted body is re-emittable, a VERIFIED one is read.
bad = [c for c in changed if c[8] == 'hand' and c[0] not in VERIFIED]
sys.exit(0 if not bad else 1)
