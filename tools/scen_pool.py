"""scen_pool.py - walk the packed SCENARIO SCRIPT POOL in a guest memdump and decode every script.

WHY THIS EXISTS (2026-11-18, fifteenth session, dossier 5z 27az): a script container is
`+0x00` id, `+0x0C` mode, `+0x10/+0x14` a pair (1, 1000), `+0x1C` a small number, `+0xCC` the
COMMAND COUNT and `+0xD0` the first command, with each command's byte length from the table at
`0x8074ED24` (word entries, indexed by opcode).  The containers are packed **back to back**: the
field's own script at `0x923E2410` (`id 0xD5`, count 4, size 0x150) is followed immediately by
`id 0xD6` at `0x923E2560`.  So one memdump of the pool region yields every script the map loaded,
which is what answers questions like "which script issues command 0x15 (set a gimmick's state) for
gimmick 1015?" without a probe run per candidate.

The walk is deliberately conservative: it validates the header fields, the count and every command
length, and on a bad record it stops and says so rather than inventing a script.

Usage:
    python tools/scen_pool.py --dump build/recomp/memdump_f6000_923C8000_10000.bin --base 0x923C8000
    ... --op 0x15                      # only containers that contain that opcode
    ... --words 0x15,0x3F7,0x2,0x4     # only commands whose first words match (hex, comma separated)
    ... --decode                       # print every command of every matched container
"""
import argparse
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from dol_xref import Dol  # noqa: E402

LEN_TABLE = 0x8074ED24
OPS = {
    0x00: 'set-gvar (fn_8039D178: fn_8039BF04(id=+0xC, src=+0x14, mode=+0x18))',
    0x02: 'MAP TRANSITION (fn_8039D3E0)',
    0x10: 'script-list op (fn_8039F08C)',
    0x12: 'script-list op (fn_8039F600)',
    0x15: 'GIMMICK command (fn_803A02C8: node=fn_803EEE10(id=+0x8, type=+0xC); if +0x14&1 -> vtable+0x70(node, +0x10) [setState], else vtable+0x40(node, args))',
    0x17: 'set-gvar from gimmick (fn_803A03C8)',
    0x19: 'actor lookup (fn_803A0520)',
    0x44: 'IF (fn_803A5FF8)',
    0x45: 'ENDIF',
}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--dump', required=True)
    ap.add_argument('--base', default='0')
    ap.add_argument('--op', default='')
    ap.add_argument('--words', default='')
    ap.add_argument('--decode', action='store_true')
    ap.add_argument('--max', type=int, default=0)
    args = ap.parse_args()

    data = open(args.dump, 'rb').read()
    base = int(args.base, 0) if args.base != '0' else 0
    dol = Dol()

    lenb = dol.read(LEN_TABLE, 512)
    def oplen(op):
        if op * 4 + 4 > len(lenb):
            return 0
        return struct.unpack('>I', lenb[op * 4:op * 4 + 4])[0]

    def w(off):
        if off < 0 or off + 4 > len(data):
            return None
        return struct.unpack('>I', data[off:off + 4])[0]

    want_op = int(args.op, 0) if args.op else None
    want_words = [int(x, 0) for x in args.words.split(',')] if args.words else None

    off = 0
    n = 0
    found = 0
    while off + 0xD0 <= len(data):
        ident = w(off)
        mode = w(off + 0xC)
        count = w(off + 0xCC)
        if ident is None or count is None or count < 1 or count > 4000 or mode is None or mode > 32:
            n += 1
            if args.max and n > args.max:
                break
            break
        # decode the command lengths
        p = off + 0xD0
        cmds = []
        ok = True
        for i in range(count):
            op = w(p)
            if op is None or op > 0x6C:
                ok = False
                break
            L = oplen(op)
            if L <= 0 or p + L > len(data):
                ok = False
                break
            words = [w(p + 4 * k) for k in range(min(L // 4, 16))]
            cmds.append((p, op, L, words))
            p += L
        if not ok:
            break
        size = p - off
        n += 1
        hit = True
        if want_op is not None:
            hit = any(c[1] == want_op for c in cmds)
        if hit and want_words:
            hit = any(c[3][:len(want_words)] == want_words for c in cmds)
        if hit:
            found += 1
            print('== container #%d at 0x%08X (offset +0x%X): id=%d mode=%d count=%d size=0x%X' % (
                n, base + off, off, ident, mode, count, size)
                if base else
                '== container #%d at +0x%X: id=%d mode=%d count=%d size=0x%X' % (n, off, ident, mode, count, size))
            if args.decode or want_op is not None or want_words:
                for (cp, op, L, words) in cmds:
                    mark = ' <== ' if (want_op is not None and op == want_op) or (want_words and words[:len(want_words)] == want_words) else ''
                    print('   +0x%04X op=0x%02X len=%3d %-70s %s%s' % (
                        cp - off, op, L, ' '.join('%08X' % x for x in words), OPS.get(op, ''), mark))
        off += size
        if args.max and n >= args.max:
            break
    print('-- walked %d container(s), %d matched, ended at +0x%X (0x%08X)' % (n, found, off, base + off))
    return 0


if __name__ == '__main__':
    sys.exit(main())
