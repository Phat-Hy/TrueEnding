"""dol_static.py - read the RETAIL DOL by virtual address, and answer the four questions the
2026-11-19 session needed about `gmk::FragileObject` and the scenario flag that gates the field.

WHY THIS EXISTS (and why `tools/dol_peek.py` is not it)
------------------------------------------------------
`dol_peek.py` reads `build/SLSEXJ/main.elf` because the DOL's header was thought to be
non-standard. It is standard: 7 text offsets, 11 data offsets, then the addresses, then the
sizes (`0x00`/`0x1C`/`0x48`/`0x64`/`0x90`/`0xAC`). The ELF is a DIFFERENT LINK - its data
region does not match the running image: `"GimmickManager"` sits at `0x80751F50` in the DOL
(exactly the address the running game reads, dossier 5z 27az) and at `0x8073FED0` in the ELF.

The sections are NOT contiguous, so neither is the address->file mapping:
    text[0] 0x80004000 size 0x2720 at file 0x000100
    text[1] 0x800081C0 size 0x7250E0 at file 0x002820
    data[5] 0x807704A0 size 0x56200 at file 0x76C580
A flat `addr - 0x80004000 + 0x100` lands **0x1AA0 bytes off inside text[1]** and **0x20 bytes
off inside data[5]** - which is exactly how this session first read the FragileObject vtable one
slot high and got a plausible-looking, wrong table. Use the section table, always.

Subcommands
-----------
    python tools/dol_static.py words <hexaddr> [count]      raw words from the image
    python tools/dol_static.py find <hexword>               where a 32-bit word is stored
    python tools/dol_static.py strfind <text>               where a C string is
    python tools/dol_static.py vtable <hexaddr>             vtable -> RTTI -> class name
    python tools/dol_static.py callers <hexaddr>            direct bl callers
    python tools/dol_static.py ids <getter> [id]            callers of a getter that pass a
                                                            literal id in r4 (`li r4,<id>`)

`vtable` is the one that names a class: a CodeWarrior object's vptr points at a word holding
the RTTI block, whose first word is the mangled name string. The `gmk::` classes resolve this
way (`0x8078CB98 -> 0x8078CC28 -> "gmk::FragileObject"`).
"""
import struct
import sys

DOL = 'orig/main.dol'


def _load():
    d = open(DOL, 'rb').read()

    def w(o):
        return struct.unpack_from('>I', d, o)[0]

    secs = []
    for i in range(7):
        if w(0x90 + 4 * i):
            secs.append((w(0x48 + 4 * i), w(0x90 + 4 * i), w(4 * i), 'text%d' % i))
    for i in range(11):
        if w(0xAC + 4 * i):
            secs.append((w(0x64 + 4 * i), w(0xAC + 4 * i), w(0x1C + 4 * i), 'data%d' % i))
    secs.sort()
    secs.append((w(0xD8), w(0xDC), None, 'bss'))
    return d, secs


DATA, SECTIONS = _load()


def read(addr, n):
    out = bytearray()
    a = addr
    while len(out) < n:
        for vaddr, size, off, _name in SECTIONS:
            if vaddr <= a < vaddr + size:
                take = min(n - len(out), vaddr + size - a)
                out += (b'\x00' * take) if off is None else DATA[off + (a - vaddr):off + (a - vaddr) + take]
                a += take
                break
        else:
            raise SystemExit('address 0x%08X is not mapped by the DOL' % a)
    return bytes(out)


def u32(addr):
    return struct.unpack('>I', read(addr, 4))[0]


def cstr(addr, limit=128):
    return read(addr, limit).split(b'\x00')[0].decode('latin-1', 'replace')


def iter_text_words():
    for vaddr, size, off, name in SECTIONS:
        if not name.startswith('text'):
            continue
        for i in range(0, size - 3, 4):
            yield vaddr + i, struct.unpack_from('>I', DATA, off + i)[0]


def sx(v, bits):
    return v - (1 << bits) if v & (1 << (bits - 1)) else v


def branch_target(w, pc):
    if (w >> 26) != 18:
        return None
    li = sx(w & 0x03FFFFFC, 26)
    return li if (w & 2) else (pc + li) & 0xFFFFFFFF


def cmd_words(a, n):
    for i in range(0, n, 4):
        w = u32(a + i)
        s = ''
        try:
            t = cstr(w, 40)
            if 3 < len(t) < 40 and all(32 <= ord(c) < 127 for c in t):
                s = '  -> "%s"' % t
        except SystemExit:
            pass
        print('%08X +%03X: %08X%s' % (a, i, w, s))


def cmd_find(w):
    needle = struct.pack('>I', w)
    hits = 0
    for vaddr, size, off, name in SECTIONS:
        if off is None:
            continue
        blob = DATA[off:off + size]
        i = 0
        while True:
            i = blob.find(needle, i)
            if i < 0:
                break
            if i % 4 == 0:
                print('  %08X  (%s +0x%X)' % (vaddr + i, name, i))
                hits += 1
            i += 1
    print('  %d hit(s)' % hits)


def cmd_strfind(text):
    needle = text.encode()
    for vaddr, size, off, name in SECTIONS:
        if off is None:
            continue
        blob = DATA[off:off + size]
        i = blob.find(needle)
        while i >= 0:
            print('  %08X  (%s +0x%X)' % (vaddr + i, name, i))
            i = blob.find(needle, i + 1)


def cmd_vtable(addr):
    rtti = u32(addr)
    name = u32(rtti) if 0x80600000 <= rtti < 0x80900000 else 0
    label = cstr(name, 80) if 0x80600000 <= name < 0x80900000 else '(no RTTI)'
    print('vptr %08X -> rtti %08X -> name %08X  %r' % (addr, rtti, name, label))
    for i in range(0, 0x80, 4):
        w = u32(addr + i)
        print('   +%02X %08X' % (i, w))


def cmd_callers(target):
    n = 0
    for pc, w in iter_text_words():
        if (w >> 26) == 18 and (w & 1) and branch_target(w, pc) == target:
            print('  %08X' % pc)
            n += 1
    print('  %d caller(s)' % n)


def id_before(site, lookback=14):
    for k in range(1, lookback):
        w = u32(site - 4 * k)
        rd = (w >> 21) & 0x1F
        op = w >> 26
        if rd != 4:
            continue
        if op == 14 and ((w >> 16) & 0x1F) == 0:
            return sx(w & 0xFFFF, 16)
        if op == 15 and ((w >> 16) & 0x1F) == 0:
            return sx((w & 0xFFFF) << 16, 32)
        if op == 24:
            continue
        return None
    return None


def cmd_ids(target, want):
    for pc, w in iter_text_words():
        if (w >> 26) == 18 and (w & 1) and branch_target(w, pc) == target:
            v = id_before(pc)
            if want is not None and v != want:
                continue
            print('  %08X  id=%s' % (pc, 'DYNAMIC' if v is None else '%d (0x%X)' % (v, v)))


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        return 1
    cmd = sys.argv[1]
    if cmd == 'words':
        cmd_words(int(sys.argv[2], 16), int(sys.argv[3], 0) if len(sys.argv) > 3 else 0x40)
    elif cmd == 'find':
        cmd_find(int(sys.argv[2], 16))
    elif cmd == 'strfind':
        cmd_strfind(sys.argv[2])
    elif cmd == 'vtable':
        cmd_vtable(int(sys.argv[2], 16))
    elif cmd == 'callers':
        cmd_callers(int(sys.argv[2], 16))
    elif cmd == 'ids':
        want = int(sys.argv[3], 0) if len(sys.argv) > 3 else None
        cmd_ids(int(sys.argv[2], 16), want)
    else:
        print(__doc__)
        return 1
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
