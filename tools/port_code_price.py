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
                                    [--check-addresses]

**AP-GF (BATCH 30): THE ADDRESS RESOLUTION WAS WRONG AND `--check-addresses` DID NOT EXIST.** This
docstring used to promise "`--check-addresses` reports how many of the resolved names pass", and the
flag was never written - so the ELF cross-check it described was never run. MEASURED on the one name
the next session was going to transliterate: the DECOMP's own linker config
(`config/symbols.txt:1824`) says `atn_HUD_projectWorldPoints = .text:0x8009F4AC; size:0x1DC`, the
runner's own coverage census (`logs_ap/coverage.tsv:28`) says `0x8009F4AC ... 476 ...`, and a
119-instruction diff against the retail stream at that address reads **119/119** - while the ELF's
symtab says **0x8009DE28**, which is a DIFFERENT function (`lwz r3,-26592(r13)` then a call to
0x800512C0). So `config/symbols.txt` is now the source for the decomp's names, the ELF is a counted
FALLBACK, and `--check-addresses` is implemented with a test that CAN fail: **the last word of the
body, at `addr + size - 4`, is `blr` (0x4E800020)** - true at 0x8009F4AC, false at the ELF's address.
"a `label_<addr>:` exists in a retail chunk" proves only that the address is SOME instruction, which
is why it could not catch this.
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


def read_decomp_symbols():
    """name -> (address, size) from `config/symbols.txt` - THE DECOMP'S OWN LINKER CONFIG.

    AP-GF: THIS IS THE SOURCE THE DECOMP'S NAMES BELONG TO, and it is the one that was missing.
    `build/symbols.map` is the RETAIL image's table and names most functions `fn_<addr>`; the decomp's
    config carries 18 173 `.text` symbols WITH THEIR SIZES, e.g.

        atn_HUD_projectWorldPoints = .text:0x8009F4AC; // type:function size:0x1DC

    which agrees with the runner's coverage census (0x8009F4AC, 476 B) and with the retail
    instruction stream (119/119 at that address). The ELF rebuild carries the same NAME at
    0x8009DE28 - a different function - so it is a fallback now and its count is printed.
    """
    sym = {}
    p = ROOT / 'config' / 'symbols.txt'
    if not p.exists():
        return sym
    for line in p.read_text(encoding='utf-8', errors='replace').splitlines():
        m = re.match(r'\s*([A-Za-z_$][\w$]*)\s*=\s*\.(\w+):0x([0-9A-Fa-f]+)\s*;(.*)$', line)
        if not m:
            continue
        addr = int(m.group(3), 16)
        sz = re.search(r'size:\s*0x([0-9A-Fa-f]+)', m.group(4))
        sym[m.group(1)] = (addr, int(sz.group(1), 16) if sz else 0)
    return sym


def read_image():
    """The loaded retail image, so a check can read a WORD at a guest address (trap (B): the
    rebuild's symtab is not an address table, and the image is what the disc actually holds)."""
    p = ROOT / 'build' / 'guest_image.mem1'
    return p.read_bytes() if p.exists() else None


def word_at(img, addr):
    o = addr - 0x80000000
    if img is None or o < 0 or o + 4 > len(img):
        return None
    return int.from_bytes(img[o:o + 4], 'big')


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


def read_coverage():
    """name -> (share_pct, samples) from `logs_ap/coverage.tsv` - THE MEASUREMENT of record.

    AP-GF: `asm_inventory.tsv` (from 2026-11-03) is a DERIVED SNAPSHOT of this file (from 2026-11-08),
    so a share in the table can be five days stale. The tool now says so instead of quietly ranking by
    the older number: for `atn_HUD_projectWorldPoints` the inventory carries 0.3420 % / 480 356
    samples and the census carries 0.357 % / 501 865. It does NOT silently re-rank - a change of
    instrument must be its own batch with its own measurement."""
    out = {}
    p = ROOT / 'logs_ap' / 'coverage.tsv'
    if not p.exists():
        return out, None
    for line in p.read_text(encoding='utf-8', errors='replace').splitlines():
        f = line.split('\t')
        if len(f) >= 6 and f[0].isdigit():
            try:
                out[f[5]] = (float(f[3]), int(f[2]))
            except ValueError:
                pass
    return out, p.stat().st_mtime


def resolve_address(n, sym, dec, elf):
    """name -> (address, provenance). THE ORDER IS THE FINDING (AP-GF).

    `fn_<ADDR>` carries its own address; `symbols.map` is the retail table; `config/symbols.txt` is
    the DECOMP'S OWN LINKER CONFIG and carries the decomp's names AND their sizes; the ELF rebuild is
    last because it is not an address table (trap (B)) - and MEASURED it was wrong for BOTH names it
    supplied: `atn_HUD_projectWorldPoints` (ELF 0x8009DE28, retail 0x8009F4AC) and
    `PlayRecordCallback_805F7050` (ELF 0x805F09A0, retail 0x805F7050 - which is the address in the
    NAME and in `config/symbols.txt:13820`).

    A `<base>_<ADDR>` name is looked up by its BASE too, because that is the only spelling the decomp's
    tables carry (trap (IIII)) - and the lookup is only used when the config's address AGREES with the
    name's suffix. A disagreement is reported, never silently preferred.
    """
    m = FN.match(n)
    if m:
        return int(m.group(1), 16), 'name'
    if n in sym:
        return sym[n], 'map'
    if n in dec:
        return dec[n][0], 'config'
    b = re.match(r'^([A-Za-z_]\w*)_([0-9A-Fa-f]{8})$', n)
    if b:
        base, suffix = b.group(1), int(b.group(2), 16)
        if base in dec:
            return (suffix, 'config-base') if dec[base][0] == suffix \
                else (suffix, 'SUFFIX-MISMATCH')
        if base in sym:
            return suffix, 'map-base'
    if n in elf:
        return elf[n][0], 'elf'
    return None, 'none'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--undefined', default=str(ROOT / 'build' / 'link_undefined_platform.txt'))
    ap.add_argument('--top', type=int, default=40)
    ap.add_argument('--check-addresses', action='store_true',
                    help='report, per decomp-named symbol, whether its resolved address can be the '
                         'retail FUNCTION START: a chunk label at it, and `blr` as the body\'s last '
                         'word')
    a = ap.parse_args()

    names = [l.strip() for l in pathlib.Path(a.undefined).read_text(encoding='utf-8').splitlines()
             if l.strip()]
    inv = read_inventory()
    sym = read_map()
    dec = read_decomp_symbols()
    elf = read_elf_symtab()
    starts, paths = chunk_index()
    cache = {}
    rows = []
    for n in names:
        addr, prov = resolve_address(n, sym, dec, elf)
        if addr is None:
            rows.append((0.0, n, None, 'unknown address', 0, '', False, False, 'none'))
            continue
        i = inv.get(n) or (inv.get('fn_%08X' % addr) if addr else None)
        if i is None:
            # THE SAME (IIII) HOLE ONE LEVEL DOWN: the census is keyed by the `asm` block's OWN name,
            # and the link's spelling is `<base>_<ADDR>`. `PlayRecordCallback_805F7050` had NO row in
            # the census at all, so its size read 0 and its share 0.0000 - the share was right by
            # accident and the SIZE was not (the config says 0x4B4 = 1 204 B; the brief's "450 B" is
            # the census's LINE column, i.e. the block's source line).
            b = re.match(r'^([A-Za-z_]\w*)_([0-9A-Fa-f]{8})$', n)
            if b:
                i = inv.get(b.group(1))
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
        rows.append((share, n, addr, src, nbytes, cpath.name if cpath else '', body, has_label, prov))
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
    byprov = {}
    for r in rows:
        byprov[r[8]] = byprov.get(r[8], 0) + 1
    print('  address provenance: %s'
          % ', '.join('%s %d' % (k, v) for k, v in sorted(byprov.items())))
    if byprov.get('elf'):
        print('  WARNING: %d name(s) still resolve through the DECOMP REBUILD\'s symtab, which is NOT '
              'an address table (trap (B)); `config/symbols.txt` has the decomp\'s own values'
              % byprov['elf'])
    cov, cov_mtime = read_coverage()
    inv_path = ROOT / 'port' / 'generated' / 'asm_inventory.tsv'
    if cov and inv_path.exists() and cov_mtime > inv_path.stat().st_mtime:
        days = (cov_mtime - inv_path.stat().st_mtime) / 86400.0
        diff = [(n, s) for n, s in ((r[1], r[0]) for r in rows) if n in cov and abs(cov[n][0] - s) > 0.0005]
        print('  WARNING: `logs_ap/coverage.tsv` (THE measurement) is %.1f day(s) NEWER than the '
              'inventory these shares come from; %d of the %d name(s) disagree by more than 0.0005 %%'
              % (days, len(diff), len(rows)))
        for n, s in sorted(diff, key=lambda t: -abs(cov[t[0]][0] - t[1]))[:5]:
            print('    %-30s inventory %.4f %%  ->  census %.4f %% (%d samples)'
                  % (n, s, cov[n][0], cov[n][1]))
    print('')
    print('%-26s %10s %8s %9s  %-22s %-4s %-4s'
          % ('symbol', 'address', 'share %', 'PPC bytes', 'src unit', 'body', 'chunk'))
    for share, n, addr, src, nbytes, cname, body, lab, prov in rows[:a.top]:
        print('%-26s %10s %8.3f %9d  %-22s %-4s %-4s'
              % (n, ('0x%08X' % addr) if addr is not None else '-', share, nbytes, src[:22],
                 'yes' if body else '-', 'yes' if lab else '-'))
    if len(rows) > a.top:
        rest = rows[a.top:]
        print('... %d more, %.3f %% of the share' % (len(rest), sum(r[0] for r in rest)))
    print('')
    cum = 0.0
    for k, (share, n, *_rest) in enumerate(rows):
        cum += share
        if k + 1 in (10, 25, 50, 100):
            print('  top %-3d buys %.3f %% of the measured runtime' % (k + 1, cum))

    if a.check_addresses:
        img = read_image()
        print('')
        print('=== the address cross-check: is the resolved address a FUNCTION START? ===')
        print('  %-30s %10s %6s %6s %6s %6s %s'
              % ('symbol', 'address', 'from', 'chunk', 'blr', 'size', 'verdict'))
        bad = 0
        checked = 0
        for share, n, addr, src, nbytes, cname, body, lab, prov in rows:
            if addr is None or prov in ('name', 'none'):
                continue
            checked += 1
            last = word_at(img, addr + (nbytes or 0) - 4) if nbytes else None
            is_blr = (last == 0x4E800020)
            size_ok = bool(nbytes) and dec.get(n, (0, 0))[1] == nbytes
            if not nbytes and not is_blr:
                # NO SIZE means the `blr` test cannot run, and a label alone is not a check - say so
                # rather than printing OK for the one case this batch exists to catch.
                okc = None
            else:
                okc = lab and (is_blr or not nbytes)
            if okc is False:
                bad += 1
            print('  %-30s 0x%08X %6s %6s %6s %6s %s'
                  % (n, addr, prov, 'yes' if lab else '-', 'yes' if is_blr else '-',
                     'yes' if size_ok else '-',
                     'OK' if okc else ('NOT A FUNCTION START - check this address'
                                       if okc is False else 'UNCHECKED (no size to bound the body)')))
        print('  %d checked, %d FAILED' % (checked, bad))
    return 0


if __name__ == '__main__':
    sys.exit(main())
