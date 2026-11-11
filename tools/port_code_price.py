"""AP-EZ (2): price the 188 CODE symbols that are all that is left of Phase 1's link.

The number is not the work list. What a translator needs, per symbol, is:

  * its MEASURED runtime share (`port/generated/asm_inventory.tsv`, the same census the decompile
    queue is ranked by) - so the order is by value and not by alphabet;
  * its size in bytes of PowerPC, i.e. how much there is to read;
  * whether the RUNNER ALREADY HAS A HAND TRANSLATION of it (`port/native/fn_<addr>.c`) - 537 bodies
    that the gate has verified call by call, in the chunk's CPUState idiom. A body that exists is not
    available C, but it IS a checked reading of the function, which is most of the work;
  * whether the DolRecomp chunk renders its instructions (one `label_<addr>:` per instruction, 459
    chunk files) - the instruction-level source.

It prints the identity `N = has a chunk label + has a runner port body + neither`, and a ranked table,
so the next session starts with a priced queue instead of a count.

    python tools/port_code_price.py [--top 40] [--undefined build/link_undefined_platform.txt]
"""
import argparse
import bisect
import os
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
FN = re.compile(r'^fn_([0-9A-F]{8})$')
CHUNK = re.compile(r'_(?:text|data)\d+_([0-9A-Fa-f]{8})\.c$')


def read_inventory():
    """name -> (file, line, bytes, samples, share_pct), from the asm census."""
    inv = {}
    p = ROOT / 'port' / 'generated' / 'asm_inventory.tsv'
    if not p.exists():
        return inv
    for i, line in enumerate(p.read_text(encoding='utf-8', errors='replace').splitlines()):
        if i == 0:
            continue
        f = line.split('\t')
        if len(f) < 6:
            continue
        try:
            inv[f[1]] = (f[0], int(f[2]), int(f[3]), int(f[4]), float(f[5]))
        except ValueError:
            pass
    return inv


def read_map():
    """name -> address, from the image's own symbol table."""
    sym = {}
    p = ROOT / 'build' / 'symbols.map'
    if not p.exists():
        return sym
    for line in p.read_text(encoding='utf-8', errors='replace').splitlines():
        f = line.split()
        if len(f) >= 3:
            try:
                sym[f[2]] = int(f[0], 16)
            except ValueError:
                pass
    return sym


def read_elf_symtab():
    """name -> (address, size) from `build/SLSEXJ/main.elf`'s SHT_SYMTAB (46 087 entries).

    THIS IS THE ONLY SOURCE THAT RESOLVES THE DECOMP'S OWN NAMES. `build/symbols.map` is the RETAIL
    image's table and it names most functions `fn_<addr>`, so the 30 named game functions in the link
    (`atn_HUD_projectWorldPoints`, `bloom_processPasses`, `dialog_renderWindow`, ...) are simply not
    in it. The ELF is the DECOMP'S REBUILD, so its addresses are only usable when they CROSS-CHECK
    against the retail layout - which the chunk labels do, because the chunks were generated from the
    retail image: `label_<addr>:` existing in a retail chunk is the proof that the rebuild's address
    is also the retail address. `--check-addresses` reports how many of the resolved names pass.

    Known to DIFFER between the two layouts (do NOT take the ELF's values): `_stack_end`
    0x808770D4 vs retail 0x808893B0, `__OSErrorTable` 0x807B92B0 vs retail 0x807CB2B0 - the rebuild
    is 73 728 bytes smaller in its data region. `_SDA_BASE_`/`_SDA2_BASE_` are in the ELF and NOT in
    `symbols.map`, and their RETAIL values are still unknown: that is a named dependency for the code
    layer, because a transliterated group-A body accesses `r2`/`r13`-relative data."""
    import struct
    p = ROOT / 'build' / 'SLSEXJ' / 'main.elf'
    sym = {}
    if not p.exists():
        return sym
    d = p.read_bytes()
    if d[:4] != b'\x7fELF':
        return sym
    e_shoff, = struct.unpack_from('>I', d, 0x20)
    e_shentsize, e_shnum, _ = struct.unpack_from('>HHH', d, 0x2E)
    for i in range(e_shnum):
        off = e_shoff + i * e_shentsize
        _name, stype, _flags, _addr, offset, size, link, _info, _align, entsize = \
            struct.unpack_from('>10I', d, off)
        if stype != 2 or not entsize:
            continue
        stroff = struct.unpack_from('>I', d, e_shoff + link * e_shentsize + 0x10)[0]
        for k in range(size // entsize):
            o = offset + k * entsize
            nm, val, sz, _inf, _oth, _shndx = struct.unpack_from('>IIIBBH', d, o)
            if nm == 0:
                continue
            end = d.index(b'\0', stroff + nm)
            sym[d[stroff + nm:end].decode('latin1')] = (val, sz)
        break
    return sym


def chunk_index():
    """([start addresses], [paths]) sorted, from the chunk file names."""
    d = ROOT / 'build' / 'recomp' / 'generated' / 'chunks'
    starts, paths = [], []
    if not d.exists():
        return starts, paths
    for p in sorted(d.glob('*.c')):
        m = CHUNK.search(p.name)
        if m:
            starts.append(int(m.group(1), 16))
            paths.append(p)
    order = sorted(range(len(starts)), key=lambda i: starts[i])
    return [starts[i] for i in order], [paths[i] for i in order]


def chunk_for(addr, starts, paths):
    if not starts:
        return None
    i = bisect.bisect_right(starts, addr) - 1
    return paths[i] if i >= 0 else None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--undefined', default=str(ROOT / 'build' / 'link_undefined_platform.txt'))
    ap.add_argument('--top', type=int, default=40)
    a = ap.parse_args()

    names = [l.strip() for l in pathlib.Path(a.undefined).read_text(encoding='utf-8').splitlines()
             if l.strip()]
    inv = read_inventory()
    sym = read_map()
    elf = read_elf_symtab()
    starts, paths = chunk_index()
    cache = {}
    rows = []
    for n in names:
        m = FN.match(n)
        addr = int(m.group(1), 16) if m else (sym.get(n) or (elf[n][0] if n in elf else None))
        if addr is None:
            rows.append((0.0, n, None, 'unknown address', 0, '', False, False))
            continue
        i = inv.get(n) or (inv.get('fn_%08X' % addr) if addr else None)
        share = i[4] if i else 0.0
        nbytes = i[2] if i else 0
        src = i[0] if i else ''
        body = (ROOT / 'port' / 'native' / ('fn_%08X.c' % addr)).exists()
        cpath = chunk_for(addr, starts, paths)
        has_label = False
        if cpath:
            if cpath not in cache:
                cache[cpath] = cpath.read_text(encoding='utf-8', errors='replace')
            has_label = ('label_%08X:' % addr) in cache[cpath]
        rows.append((share, n, addr, src, nbytes, cpath.name if cpath else '', body, has_label))
    rows.sort(key=lambda r: -r[0])
    have_body = sum(1 for r in rows if r[6])
    have_label = sum(1 for r in rows if r[7])
    neither = sum(1 for r in rows if not r[6] and not r[7])
    share_body = sum(r[0] for r in rows if r[6])
    share_all = sum(r[0] for r in rows)

    print('the %d CODE symbols that are all that is left (plus WinMain, which is the boot entry):'
          % len(names))
    # the 3 bodies ALSO have chunk labels, so the identity must not double count them
    print('  identity: %d = %d with a chunk label (of which %d ALSO have a runner port body)'
          ' + %d with NEITHER' % (len(names), have_label, have_body, neither))
    if neither:
        print('  NEITHER: %s' % ', '.join(r[1] for r in rows if not r[6] and not r[7]))
    print('  measured runtime share: %.3f %% in total; %.3f %% of it is already in a runner port body'
          % (share_all, share_body))
    resolved_by_elf = [r for r in rows if r[2] is not None and not FN.match(r[1]) and r[1] not in sym]
    if resolved_by_elf:
        ok = sum(1 for r in resolved_by_elf if r[7])
        print('  %d symbol(s) take their address from the DECOMP REBUILD\'s symtab'
              ' (build/SLSEXJ/main.elf): %d land on a RETAIL chunk label, i.e. cross-checked; %d not'
              % (len(resolved_by_elf), ok, len(resolved_by_elf) - ok))
    print('')
    print('%-26s %8s %9s  %-22s %-4s %-4s' % ('symbol', 'share %', 'PPC bytes', 'src unit', 'body', 'chunk'))
    for share, n, addr, src, nbytes, cname, body, lab in rows[:a.top]:
        print('%-26s %8.3f %9d  %-22s %-4s %-4s'
              % (n, share, nbytes, src[:22], 'yes' if body else '-', 'yes' if lab else '-'))
    if len(rows) > a.top:
        rest = rows[a.top:]
        print('... %d more, %.3f %% of the share' % (len(rest), sum(r[0] for r in rest)))
    print('')
    cum = 0.0
    for k, (share, n, *_rest) in enumerate(rows):
        cum += share
        if k + 1 in (10, 25, 50, 100):
            print('  top %-3d buys %.3f %% of the measured runtime' % (k + 1, cum))
    return 0


if __name__ == '__main__':
    sys.exit(main())
