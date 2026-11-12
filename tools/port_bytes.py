"""5c.46 AP-FC: DERIVE a decomp symbol's RETAIL address by matching its BYTES, because a name that
carries no address and a rebuild's symtab are both only claims.

The problem this answers, measured. `tools/port_boot_order.py` resolved 172 of the 177 missing CODE
symbols to an address: **153 from `build/symbols.map`** (retail, with sizes) and **19 from
`build/SLSEXJ/main.elf`**'s symtab - and the ELF is the DECOMP'S REBUILD, which is **73 460 bytes
smaller** than the retail image, so its text addresses are its own layout. Proof that this matters:
`dtor_80084684` is **0x80084684 in the retail map** and **0x80083000 in the ELF**, and
`town_updateInteractionPoints` - a symbol that appears ONLY in the ELF - is at 0x80082450 there,
which no retail call site targets. A graph built on those addresses is not a measurement.

THE DERIVATION: take the function's BYTES out of the ELF (through its PT_LOAD segments, so the
vaddr->file-offset map is the ELF's own) and search the RETAIL image (`build/guest_image.mem1`, a
flat 64 MiB MEM1 at 0x80000000, produced by `tools/port_image.py`) for an exact match. A matching
decomp puts the same bytes at the same-aligned address; a function of >= 24 bytes is unique in a
19 MB text. So:

  * AGREE    - the byte match is the address the ELF claimed, i.e. that address is retail;
  * RETARGET - the byte match is a DIFFERENT address, which is the retail one and the ELF's is not;
  * UNIQUE   - exactly one hit (what every line must be for the derivation to be usable);
  * AMBIGUOUS/NOT FOUND - named, never guessed.

Usage:
    python tools/port_bytes.py                     # the 177's addresses, by provenance and by bytes
    python tools/port_bytes.py --write build/retail_addr.tsv   # addr per symbol, for the other tools
"""
import argparse
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ELF = os.path.join(ROOT, 'build', 'SLSEXJ', 'main.elf')
SYMMAP = os.path.join(ROOT, 'build', 'symbols.map')
IMAGE = os.path.join(ROOT, 'build', 'guest_image.mem1')
UNDEF = os.path.join(ROOT, 'build', 'link_undefined_platform.txt')
MEM1_BASE = 0x80000000
MIN_SIZE = 24          # below this a byte match is not evidence


def read_elf():
    """(symtab name -> (addr, size), [(vaddr, offset, filesz)]) for a BIG-ENDIAN ELF32."""
    d = open(ELF, 'rb').read()
    if d[:4] != b'\x7fELF' or d[4] != 1:
        raise SystemExit('%s is not an ELF32' % ELF)
    en = '>' if d[5] == 2 else '<'
    e_phoff = struct.unpack_from(en + 'I', d, 0x1C)[0]
    e_phentsize = struct.unpack_from(en + 'H', d, 0x2A)[0]
    e_phnum = struct.unpack_from(en + 'H', d, 0x2C)[0]
    e_shoff = struct.unpack_from(en + 'I', d, 0x20)[0]
    e_shentsize = struct.unpack_from(en + 'H', d, 0x2E)[0]
    e_shnum = struct.unpack_from(en + 'H', d, 0x30)[0]
    segs = []
    for i in range(e_phnum):
        off = e_phoff + i * e_phentsize
        p_type = struct.unpack_from(en + 'I', d, off)[0]
        if p_type != 1:                       # PT_LOAD
            continue
        p_offset, p_vaddr, _, p_filesz = struct.unpack_from(en + 'IIII', d, off + 4)
        segs.append((p_vaddr, p_offset, p_filesz))
    sym = {}
    for i in range(e_shnum):
        off = e_shoff + i * e_shentsize
        if struct.unpack_from(en + 'I', d, off + 4)[0] != 2:
            continue
        sh_offset, sh_size = struct.unpack_from(en + 'II', d, off + 0x10)
        sh_link = struct.unpack_from(en + 'I', d, off + 0x18)[0]
        str_off = struct.unpack_from(en + 'I', d, e_shoff + sh_link * e_shentsize + 0x10)[0]
        for k in range(sh_size // 16):
            st_name, st_value, st_size = struct.unpack_from(en + 'III', d, sh_offset + k * 16)
            if st_name == 0 or st_value == 0 or st_size == 0:
                continue
            end = d.index(b'\0', str_off + st_name)
            name = d[str_off + st_name:end].decode('ascii', 'replace')
            sym.setdefault(name, (st_value, st_size))
    return d, sym, segs


def bytes_of(d, segs, vaddr, size):
    for p_vaddr, p_offset, p_filesz in segs:
        if p_vaddr <= vaddr < p_vaddr + p_filesz:
            off = p_offset + (vaddr - p_vaddr)
            return d[off:off + size]
    return None


def read_decomp_symbols():
    """name -> (address, size) from `config/symbols.txt`, THE DECOMP'S OWN LINKER CONFIG.

    AP-GF: this is the source the decomp's names belong to, and it was missing here as well. It
    carries 18 173 `.text` symbols with addresses AND sizes, so a name the ELF resolves
    (`atn_HUD_projectWorldPoints`: ELF 0x8009DE28, config 0x8009F4AC) gets a second, independent
    reading - and the config is the one that agrees with `logs_ap/coverage.tsv` and with the retail
    instruction stream (119/119).
    """
    dec = {}
    p = os.path.join(ROOT, 'config', 'symbols.txt')
    if not os.path.exists(p):
        return dec
    for line in open(p, encoding='utf-8', errors='replace'):
        m = re.match(r'\s*([A-Za-z_$][\w$]*)\s*=\s*\.(\w+):0x([0-9A-Fa-f]+)\s*;(.*)$', line)
        if not m:
            continue
        sz = re.search(r'size:\s*0x([0-9A-Fa-f]+)', m.group(4))
        dec[m.group(1)] = (int(m.group(3), 16), int(sz.group(1), 16) if sz else 0)
    return dec


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--write', default=None, help='write addr<TAB>size<TAB>symbol for the resolved')
    a = ap.parse_args()
    for p in (ELF, SYMMAP, IMAGE):
        if not os.path.exists(p):
            print('missing %s' % p)
            return 2

    d, elf, segs = read_elf()
    image = open(IMAGE, 'rb').read()
    sym = {}
    for line in open(SYMMAP, encoding='utf-8', errors='replace'):
        f = line.split()
        if len(f) >= 3:
            try:
                sym[f[2]] = (int(f[0], 16), int(f[1], 16))
            except ValueError:
                pass
    missing, seen = [], set()
    for line in open(UNDEF, encoding='utf-8', errors='replace'):
        n = line.strip()
        if n and n not in seen:
            seen.add(n)
            missing.append(n)

    print('ELF: %d segment(s), %d symbol(s) ; retail image %d byte(s) ; missing %d'
          % (len(segs), len(elf), len(image), len(missing)))
    by_name = by_map = by_elf = by_dec = 0
    agree = retarget = ambiguous = notfound = small = 0
    dec = read_decomp_symbols()
    rows, problems = [], []
    for n in missing:
        m = re.match(r'^(.+)_([0-9A-Fa-f]{8})$', n)
        if m and not n.startswith('lbl_'):
            addr, size, prov = int(m.group(2), 16), (sym.get(n) or elf.get(n) or (0, 0))[1], 'name'
            by_name += 1
        elif n in sym:
            addr, size, prov = sym[n][0], sym[n][1], 'map'
            by_map += 1
        elif n in dec:
            addr, size, prov = dec[n][0], dec[n][1], 'config'
            by_dec += 1
        elif n in elf:
            addr, size, prov = elf[n][0], elf[n][1], 'elf'
            by_elf += 1
        else:
            b = re.match(r'^([A-Za-z_]\w*)_([0-9A-Fa-f]{8})$', n)
            if b and b.group(1) in dec and dec[b.group(1)][0] == int(b.group(2), 16):
                addr, size, prov = dec[b.group(1)][0], dec[b.group(1)][1], 'config-base'
                by_dec += 1
            else:
                continue
        # the BYTE derivation, for every symbol whose bytes we can read out of the ELF
        verdict, found = 'no-bytes', None
        if size >= MIN_SIZE and n in elf:
            blobby = bytes_of(d, segs, elf[n][0], min(size, elf[n][1] or size))
            if blobby and len(blobby) >= MIN_SIZE:
                hits, start = [], 0
                while True:
                    i = image.find(blobby, start)
                    if i < 0:
                        break
                    hits.append(MEM1_BASE + i)
                    start = i + 1
                    if len(hits) > 4:
                        break
                if len(hits) == 1:
                    found = hits[0]
                    if found == addr:
                        verdict = 'AGREE'
                        agree += 1
                    else:
                        verdict = 'RETARGET'
                        retarget += 1
                        problems.append((n, prov, addr, found, size))
                elif not hits:
                    verdict = 'NOT-FOUND'
                    notfound += 1
                else:
                    verdict = 'AMBIGUOUS'
                    ambiguous += 1
            else:
                small += 1
        else:
            small += 1
        rows.append((found if found is not None else addr, size, n, prov, verdict))

    print('\naddress provenance: name %d / map %d / config %d / ELF %d  (total %d)'
          % (by_name, by_map, by_dec, by_elf, by_name + by_map + by_dec + by_elf))
    print('byte derivation   : AGREE %d / RETARGET %d / AMBIGUOUS %d / NOT-FOUND %d / '
          'too small to match %d' % (agree, retarget, ambiguous, notfound, small))
    if problems:
        print('\nRETARGETED (the ELF address is NOT the retail one - this is the correction):')
        for n, prov, addr, found, size in problems[:20]:
            print('  %-30s %-4s ELF 0x%08X -> retail 0x%08X  (%d B)' % (n, prov, addr, found, size))
        if len(problems) > 20:
            print('  ... %d more' % (len(problems) - 20))
    if a.write:
        with open(os.path.join(ROOT, a.write), 'w', encoding='utf-8', newline='\n') as fh:
            fh.write('# 5c.46 AP-FC: symbol -> retail address, by NAME, else MAP, else BYTES\n')
            for addr, size, n, prov, verdict in sorted(rows, key=lambda r: r[0]):
                fh.write('%08X\t%04X\t%-30s\t%s\t%s\n' % (addr, size, n, prov, verdict))
        print('\nwrote %s (%d row(s))' % (a.write, len(rows)))
    return 0


if __name__ == '__main__':
    sys.exit(main())
