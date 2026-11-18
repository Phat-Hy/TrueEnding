"""scen_script.py - decode a SCENARIO SCRIPT container out of a guest memdump.

WHY THIS EXISTS (2026-11-18, fifteenth session): dossier 5z 27aw read the two records around
`0x923E2410`/`0x923E24E0` as "input command 0x17 / output command 0xD5" and concluded that the
dispatcher re-executes command 0x17 forever.  The disassembly says otherwise and this tool proves it
from the bytes:

  * `0x923E2410` is a SCRIPT CONTAINER: `+0xCC` = command count, `+0xD0` = the first command.
  * `0x923E24E0` = `0x923E2410 + 0xD0` is therefore the FIRST COMMAND of that script, not an "input
    record", and the `0xD5` word at `0x923E2410` is the container's own header, not an "output command".
  * every command is variable length: `lengthTable[opcode]` at `0x8074ED24` (rodata, word entries)
    gives its byte length, and the opcode's handler is `0x8074F0B0 + opcode*12 + 8` (a CodeWarrior
    pointer-to-member-function table; entry 2 = fn_8039D3E0 = the map-transition issuer).

So this tool answers, from one memdump: what does the field script actually SAY, where does it jump,
and does it contain the map-transition command (opcode 2) at all.

Usage:
    python tools/scen_script.py --base 0x923E2410 --dump build/recomp/memdump_f6000_923E2410_2000.bin
    python tools/scen_script.py --base 0x923E2410 --dump <file> --max 64

The length table and the handler table are read out of `orig/main.dol` (same reader as dol_xref.py),
and the handler names are resolved against the .fn labels in asm/asm/auto_03_80376B68_text.s when
that file is present.
"""
import argparse
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from dol_xref import Dol  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ASM = os.path.join(ROOT, 'asm', 'asm', 'auto_03_80376B68_text.s')
LEN_TABLE = 0x8074ED24
HANDLER_TABLE = 0x8074F0B0
HANDLER_STRIDE = 12

# opcode -> short meaning, filled only where the disassembly has been read (see dossier 5z 27az).
OPINION = {
    0x02: 'MAP TRANSITION (fn_8039D3E0: +8 kind 0/2 start, 1/3 reload; +0xC map, +0x10 spawn)',
    0x10: 'queue/script-list op (fn_8039F08C writes state+0x12C/+0x130)',
    0x12: 'queue/script-list op (fn_8039F600)',
    0x17: 'set gvar: find node (id=+8, type=+0xC), gvar[+0x18] = node->0x54|vtable (fn_803A03C8 -> fn_8039BF04)',
    0x19: 'actor lookup (+8 kind 0..3, +0xC id) then fn_8039FBFC (fn_803A0520)',
    0x44: 'IF: fn_8039C7F0(+8 a_type,+0xC a_id,+0x10 b_type,+0x14 b,+0x18 cmp) != 0 -> fall through, else jump to matching 0x45',
    0x45: 'ENDIF / else of 0x44',
}
CMP = {5: '==', 6: '!=', 7: '<', 8: '>', 9: '<=', 10: '>='}


def load_handler_names():
    names = {}
    if not os.path.exists(ASM):
        return names
    fn = None
    with open(ASM, encoding='utf-8', errors='replace') as fh:
        for line in fh:
            m = re.match(r'\.fn (fn_[0-9A-F]{8}),', line)
            if m:
                fn = m.group(1)
                continue
            m = re.search(r'/\* ([0-9A-F]{8}) ', line)
            if m and fn:
                names[int(m.group(1), 16)] = fn
    return names


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--base', default='0x923E2410')
    ap.add_argument('--dump', required=True)
    ap.add_argument('--max', type=int, default=0)
    args = ap.parse_args()

    base = int(args.base, 0)
    data = open(args.dump, 'rb').read()
    dol = Dol()

    def w(off):
        return struct.unpack('>I', data[off:off + 4])[0]

    def signed(v):
        return v - (1 << 32) if v & 0x80000000 else v

    def lens():
        return dol.read(LEN_TABLE, 512)

    lenw = lens()
    def oplen(op):
        if op * 4 + 4 > len(lenw):
            return 0
        return struct.unpack('>I', lenw[op * 4:op * 4 + 4])[0]

    names = load_handler_names()

    def handler(op):
        if op * HANDLER_STRIDE + 12 > 0x538:
            return None
        b = dol.read(HANDLER_TABLE + op * HANDLER_STRIDE + 8, 4)
        return struct.unpack('>I', b)[0] if len(b) == 4 else None

    count = w(0xCC)
    print('container 0x%08X: count(+0xCC)=%d  first command at 0x%08X' % (base, count, base + 0xD0))
    print('header: ' + ' '.join('%08X' % w(i * 4) for i in range(8)))
    if count <= 0 or count > 4096:
        print('!! count looks wrong - is this really a script container?')
        return 1
    off = 0xD0
    n = 0
    while n < count and off + 8 <= len(data):
        op = w(off)
        L = oplen(op)
        words = [w(off + i * 4) if off + i * 4 + 4 <= len(data) else 0 for i in range(max(4, L // 4))]
        addr = base + off
        flag = (words[1] & 1)
        h = handler(op)
        hn = names.get(h, '') if h else ''
        tag = OPINION.get(op, '')
        print('%3d  %08X  op=0x%02X len=%3d%s %-18s %s' % (n, addr, op, L, ' FLAG1' if flag else '      ', hn, tag))
        print('      ' + ' '.join('%08X' % x for x in words))
        if L <= 0 or off + L <= off:
            print('      !! zero length - stopping')
            break
        off += L
        n += 1
        if args.max and n >= args.max:
            break
    if n < count:
        print('!! stopped after %d of %d commands (dump too short or bad length)' % (n, count))
    else:
        print('-- all %d commands decoded, script ends at 0x%08X' % (n, base + off))
    # does the script contain the transition?
    off = 0xD0
    hits = []
    for i in range(count):
        if off + 4 > len(data):
            break
        op = w(off)
        if op == 2:
            hits.append(base + off)
        L = oplen(op)
        if L <= 0:
            break
        off += L
    print('map-transition commands (op 2): %s' % (['0x%08X' % h for h in hits] if hits else 'NONE'))
    return 0


if __name__ == '__main__':
    sys.exit(main())
