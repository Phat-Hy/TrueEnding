"""AP-EZ (2): read the guest IMAGE, derive the two symbols the data layer refused to place, and emit
the flat MEM1/MEM2 image a boot harness copies into the mapped regions.

## The two symbols

`tools/port_defsym.py` reported `_stack_addr` / `_stack_end` as UNRESOLVED - "linker-script symbols of
the original CW build, i.e. a BOOT PARAMETER, named instead of invented". That was right about the
source and wrong about the availability: **the application's own linker script is in this tree**,
`asm/ldscript.lcf`, and it defines both in terms of the image's own extent:

    _stack_end     = _f_sbss2 + SIZEOF(.sbss2);           /* the end of the static image  */
    _stack_addr    = (_stack_end + 0x10000 + 0x7) & ~0x7;  /* + the 64 KiB main stack     */
    _db_stack_addr = (_stack_addr + 0x2000);               /* + the  8 KiB debugger stack */
    __ArenaLo      = (_db_stack_addr + 0x1f) & ~0x1f;
    __ArenaHi      = 0x81700000;

`.sbss2` is the LAST section of the `GROUP`, and `_stack_end` is the end of the static image - which in
a DOL is exactly `bssAddress + bssSize`, a field the header states. So both symbols are DERIVED from
the image, with the linker script as the source, and they are placed with the same discipline as the
other 352 data symbols rather than being called unknowable.

THE CROSS-CHECK IS THE ACCEPTED REFERENCE ITSELF: `logs_ap/gate_b101_penult_ship.log` prints

    BSS: 0x807C66C0 - 0x808893B0 (797936 bytes zeroed)
    stackBase=0x808993B0 stackEnd=0x808893B0 (SP=0x80898E98, in-window=yes)

so the shipped state measures `_stack_end = 0x808893B0` and `_stack_addr = 0x808993B0`, and the
linker-script arithmetic on that number gives exactly `0x808993B0`. If this tool's derivation disagrees
with those two numbers it says so and exits non-zero.

## WHICH IMAGE

**`orig/main.dol` - the retail image - is the authoritative one**, because that is what the accepted
reference loads: its BSS lands at `0x807C66C0` and its static end at `0x808893B0`, the two numbers the
gate log prints. `build/SLSEXJ/main.dol` and `build/SLSEXJ/main.elf` are the DECOMP'S REBUILD and have a
DIFFERENT layout (bss `0x807B46C0`, extents `0x808770D4` - 73 460 bytes smaller), so they cannot be the
load source for a build that has to match the retail picture; they are useful for their SECTION NAMES,
and this tool reports the difference as a number instead of ignoring it.

The ELF is also the tie-breaker for the header itself: `tools/dol_peek.py` records that "the DOL in this
tree has a non-standard section header (textSize[0] reads as 0x8086E140)". That claim is about a
mis-parse of the field ORDER (the first version of this tool made the same mistake and reported
"9 implausible sections"): the DOL header is

    0x0000 u32 textOffset[7]   0x001C u32 dataOffset[11]
    0x0048 u32 textAddress[7]  0x0064 u32 dataAddress[11]
    0x0090 u32 textSize[7]     0x00AC u32 dataSize[11]
    0x00D8 u32 bssAddress      0x00DC u32 bssSize        0x00E0 u32 entryPoint

and with that order both DOLs parse sanely and agree with the ELF on the entry point (0x80004050).

Usage:
    python tools/port_image.py                        # orig/main.dol -> build/guest_image.{mem1,mem2}
    python tools/port_image.py --out <stem> --defsym-out <rsp>
"""
import argparse
import os
import struct
import sys

MEM1_BASE, MEM2_BASE = 0x80000000, 0x90000000
MEM1_SIZE, MEM2_SIZE = 64 * 1024 * 1024, 64 * 1024 * 1024
DOL_TEXT, DOL_DATA = 7, 11

# the accepted reference's own measurement (logs_ap/gate_b101_penult_ship.log)
REF_BSS_START = 0x807C66C0
REF_STATIC_END = 0x808893B0
REF_STACK_ADDR = 0x808993B0


def read_dol(path):
    data = open(path, 'rb').read()
    if len(data) < 0x100:
        raise SystemExit('%s is too short to be a DOL' % path)
    toff = struct.unpack_from('>%dI' % DOL_TEXT, data, 0x00)
    doff = struct.unpack_from('>%dI' % DOL_DATA, data, 0x1C)
    taddr = struct.unpack_from('>%dI' % DOL_TEXT, data, 0x48)
    daddr = struct.unpack_from('>%dI' % DOL_DATA, data, 0x64)
    tsize = struct.unpack_from('>%dI' % DOL_TEXT, data, 0x90)
    dsize = struct.unpack_from('>%dI' % DOL_DATA, data, 0xAC)
    bss_addr, bss_size, entry = struct.unpack_from('>3I', data, 0xD8)
    secs = []
    for i in range(DOL_TEXT):
        if tsize[i]:
            secs.append(('text%d' % i, taddr[i], tsize[i], toff[i]))
    for i in range(DOL_DATA):
        if dsize[i]:
            secs.append(('data%d' % i, daddr[i], dsize[i], doff[i]))
    return data, entry, secs, bss_addr, bss_size


def read_elf(path):
    data = open(path, 'rb').read()
    if data[:4] != b'\x7fELF':
        raise SystemExit('%s is not an ELF' % path)
    if data[4] != 1 or data[5] != 2:
        raise SystemExit('expected ELF32 big-endian (class=%d data=%d)' % (data[4], data[5]))
    e_entry, = struct.unpack_from('>I', data, 0x18)
    e_phoff, = struct.unpack_from('>I', data, 0x1C)
    e_phentsize, e_phnum = struct.unpack_from('>HH', data, 0x2A)
    segs = []
    for i in range(e_phnum):
        off = e_phoff + i * e_phentsize
        p_type, p_offset, p_vaddr, p_paddr, p_filesz, p_memsz = struct.unpack_from('>6I', data, off)
        if p_type == 1 and p_memsz:
            segs.append((p_vaddr, p_filesz, p_memsz, p_offset))
    return data, e_entry, segs


def read_elf_sections_and_symbols(path):
    """AP-FA item (b): the rebuild's SECTION ADDRESSES and its `_SDA_BASE_`/`_SDA2_BASE_` values.
    Used ONLY to validate the +0x8000 convention on the rebuild's own layout - never as the retail
    values (its layout is 73 460 B smaller; see the header of this tool)."""
    data = open(path, 'rb').read()
    if data[:4] != b'\x7fELF' or data[4] != 1 or data[5] != 2:
        return {}, {}
    e_shoff, = struct.unpack_from('>I', data, 0x20)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from('>HHH', data, 0x2E)
    secs = []
    for i in range(e_shnum):
        off = e_shoff + i * e_shentsize
        f = struct.unpack_from('>10I', data, off)
        secs.append(f)
    stroff = secs[e_shstrndx][4]

    def sname(off):
        end = data.index(b'\0', stroff + off)
        return data[stroff + off:end].decode('latin-1')

    sections = {}
    for f in secs:
        sections[sname(f[0])] = (f[3], f[5])       # (addr, size)
    symbols = {}
    symtab = next((f for f in secs if f[1] == 2), None)   # SHT_SYMTAB
    if symtab:
        offset, size, link, entsize = symtab[4], symtab[5], symtab[6], symtab[9]
        strtab = secs[link]
        strdata = data[strtab[4]:strtab[4] + strtab[5]]
        for i in range(size // entsize):
            st_name, st_value = struct.unpack_from('>II', data, offset + i * entsize)
            end = strdata.index(b'\0', st_name)
            symbols[strdata[st_name:end].decode('latin-1')] = st_value
    return sections, symbols


def sda_displacements(chunk_dir):
    """Every `r2`/`r13` displacement in the retail code, read from the chunks' own disassembly
    comments. A SECOND DERIVATION of the SDA pair: with the right base every one of these
    accesses must land inside its section, and the lowest `r13` access must be exactly the first
    byte of `.sdata`."""
    import re
    pat = re.compile(r'// [0-9A-F]{8}: \S+\s+[^,]+, (-?\d+)\((r13|r2)\)')
    lo = {'r13': 0, 'r2': 0}
    hi = {'r13': -10 ** 9, 'r2': -10 ** 9}
    n = {'r13': 0, 'r2': 0}
    if not os.path.isdir(chunk_dir):
        return None
    for fn in sorted(os.listdir(chunk_dir)):
        if not fn.endswith('.c'):
            continue
        for line in open(os.path.join(chunk_dir, fn), encoding='utf-8', errors='replace'):
            m = pat.search(line)
            if not m:
                continue
            d = int(m.group(1))
            r = m.group(2)
            n[r] += 1
            lo[r] = min(lo[r], d)
            hi[r] = max(hi[r], d)
    return {'n': n, 'lo': lo, 'hi': hi}


def region_of(addr):
    if MEM1_BASE <= addr < MEM1_BASE + MEM1_SIZE:
        return 'MEM1'
    if MEM2_BASE <= addr < MEM2_BASE + MEM2_SIZE:
        return 'MEM2'
    return None


def derive(stack_end):
    stack_addr = (stack_end + 0x10000 + 0x7) & ~0x7
    db_stack_addr = stack_addr + 0x2000
    arena_lo = (db_stack_addr + 0x1f) & ~0x1f
    return stack_addr, db_stack_addr, arena_lo, 0x81700000


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--dol', default=os.path.join('orig', 'main.dol'),
                    help='the RETAIL image (default), because that is what the accepted reference loads')
    ap.add_argument('--elf', default=os.path.join('build', 'SLSEXJ', 'main.elf'),
                    help='the decomp\'s rebuild - cross-check only, its layout differs')
    ap.add_argument('--out', default=os.path.join('build', 'guest_image'))
    ap.add_argument('--defsym-out', default=os.path.join('build', 'image_defsym.rsp'))
    a = ap.parse_args()

    if not os.path.exists(a.dol):
        print('no DOL at %s - pass --dol' % a.dol)
        return 2
    ddata, entry, secs, bss_addr, bss_size = read_dol(a.dol)
    static_end = bss_addr + bss_size
    print('DOL: %s (%d bytes, %d section(s), entry 0x%08X)'
          % (a.dol, len(ddata), len(secs), entry))

    bad, outside, mem1_bytes, file_bytes = [], [], 0, 0
    for name, addr, size, off in secs:
        reg = region_of(addr)
        if reg is None or addr + size > MEM1_BASE + MEM1_SIZE:
            bad.append((name, addr, size))
            reg = reg or 'OUTSIDE'
        if off + size > len(ddata):
            outside.append((name, off, size))
        if reg == 'MEM1':
            mem1_bytes = max(mem1_bytes, addr + size)
        file_bytes += size
        print('  %-6s %s  0x%08X .. 0x%08X  %8d byte(s) at file offset 0x%X'
              % (name, reg, addr, addr + size, size, off))
    print('  identity: %d section(s) = %d in MEM1 + %d in MEM2 + %d outside a mapped region'
          % (len(secs),
             sum(1 for s in secs if region_of(s[1]) == 'MEM1'),
             sum(1 for s in secs if region_of(s[1]) == 'MEM2'), len(bad)))
    if bad:
        for name, addr, size in bad:
            print('    UNMAPPABLE %s 0x%08X + 0x%X' % (name, addr, size))
        return 1
    if outside:
        for name, off, size in outside:
            print('    TRUNCATED %s: file offset 0x%X + 0x%X is past the end of the file'
                  % (name, off, size))
        return 1
    print('  file image %d byte(s) ; sections end at 0x%08X ; BSS 0x%08X + 0x%X = 0x%08X'
          % (file_bytes, mem1_bytes, bss_addr, bss_size, static_end))
    # THE BSS RANGE IS NOT A TAIL GAP: `asm/ldscript.lcf`'s GROUP is
    #     .data .bss .sdata .sbss .sdata2 .sbss2
    # so `.bss` sits in the MIDDLE and three data sections live ABOVE it, inside bssAddress..+bssSize.
    # A loader that copies the sections and then zeroes the whole bss range DESTROYS them; the rule has
    # to be "zero the complement". This is measured, not assumed - the sections above bss are named.
    covered = [s for s in secs if bss_addr <= s[1] < static_end]
    print('  BSS range 0x%08X..0x%08X covers %d section(s) ABOVE it: %s'
          % (bss_addr, static_end, len(covered),
             ', '.join('%s@0x%08X' % (s[0], s[1]) for s in covered) if covered else 'none'))
    print('  -> the loader must ZERO THE COMPLEMENT of those sections, not the whole range')

    ok = True

    # ---- item (b): THE SDA PAIR, from the same script and the same image -----------------------
    # `asm/ldscript.lcf` orders the group `.data .bss .sdata .sbss .sdata2 .sbss2`, so the two
    # FILE-BACKED sections inside the bss range are `.sdata` and `.sdata2`, in address order. The
    # SDA bases are those addresses + 0x8000 (the EABI convention, validated below on the rebuild),
    # and the pair is CROSS-CHECKED against the retail code's own r2/r13 displacements.
    above = sorted(covered, key=lambda s: s[1])
    sda_base = sda2_base = 0
    if len(above) >= 2:
        sdata_addr, sdata2_addr = above[0][1], above[1][1]
        sda_base, sda2_base = sdata_addr + 0x8000, sdata2_addr + 0x8000
        print('\nthe SDA pair (item (b)), derived the way _stack_addr was:')
        print('  .sdata         = 0x%08X   (the first file-backed section above .bss)' % sdata_addr)
        print('  .sdata2        = 0x%08X   (the second)' % sdata2_addr)
        print('  _SDA_BASE_     = 0x%08X   (.sdata  + 0x8000 -> r13)' % sda_base)
        print('  _SDA2_BASE_    = 0x%08X   (.sdata2 + 0x8000 -> r2 )' % sda2_base)
        align_ok = (sdata_addr % 0x10 == 0) and (sdata2_addr % 0x20 == 0)
        print('  section alignment: .sdata %s 0x10, .sdata2 %s 0x20 -> %s'
              % ('aligned to' if sdata_addr % 0x10 == 0 else 'NOT aligned to',
                 'aligned to' if sdata2_addr % 0x20 == 0 else 'NOT aligned to',
                 'ok' if align_ok else 'MISALIGNED'))
        ok = ok and align_ok

        # CROSS-CHECK 1: the convention, on the DECOMP'S REBUILD (whose own section addresses and
        # SDA symbols are both readable). If +0x8000 is not its rule, this derivation is wrong.
        if os.path.exists(a.elf):
            esec, esym = read_elf_sections_and_symbols(a.elf)
            if '.sdata' in esec and '_SDA_BASE_' in esym and '.sdata2' in esec and '_SDA2_BASE_' in esym:
                d1 = esym['_SDA_BASE_'] - esec['.sdata'][0]
                d2 = esym['_SDA2_BASE_'] - esec['.sdata2'][0]
                print('  cross-check 1 (the convention, on the REBUILD\'s own layout): .sdata 0x%08X'
                      ' -> _SDA_BASE_ 0x%08X (+0x%X) ; .sdata2 0x%08X -> _SDA2_BASE_ 0x%08X (+0x%X) -> %s'
                      % (esec['.sdata'][0], esym['_SDA_BASE_'], d1, esec['.sdata2'][0],
                         esym['_SDA2_BASE_'], d2, 'AGREE on +0x8000'
                         if d1 == 0x8000 and d2 == 0x8000 else 'DISAGREE'))
                ok = ok and (d1 == 0x8000 and d2 == 0x8000)

        # CROSS-CHECK 2: the RESULT, against every r2/r13 displacement in the retail code. This is a
        # second derivation, not a corroboration: the base is pinned by containment, and by the
        # lowest r13 access landing exactly on .sdata's first byte.
        dis = sda_displacements(os.path.join('build', 'recomp', 'generated', 'chunks'))
        if dis and dis['n']['r13'] and dis['n']['r2']:
            print('  cross-check 2 (the result, against the retail code\'s OWN displacements):')
            print('    r13: %d access(es), displacement %d..%d -> 0x%08X..0x%08X   [.sdata 0x%08X.., '
                  '.sbss ends 0x%08X]'
                  % (dis['n']['r13'], dis['lo']['r13'], dis['hi']['r13'],
                     sda_base + dis['lo']['r13'], sda_base + dis['hi']['r13'], sdata_addr,
                     sdata2_addr))
            print('    r2 : %d access(es), displacement %d..%d -> 0x%08X..0x%08X   [.sdata2 0x%08X..'
                  ', .sbss2 ends 0x%08X]'
                  % (dis['n']['r2'], dis['lo']['r2'], dis['hi']['r2'],
                     sda2_base + dis['lo']['r2'], sda2_base + dis['hi']['r2'], sdata2_addr,
                     static_end))
            sda_lo = sda_base + dis['lo']['r13']
            sda_hi = sda_base + dis['hi']['r13']
            sda2_lo = sda2_base + dis['lo']['r2']
            sda2_hi = sda2_base + dis['hi']['r2']
            in_sda = sdata_addr <= sda_lo and sda_hi < sdata2_addr
            in_sda2 = sdata2_addr <= sda2_lo and sda2_hi < static_end
            print('    containment: r13 %s ; r2 %s ; lowest r13 access is .sdata\'s first byte: %s'
                  % ('INSIDE .sdata/.sbss' if in_sda else 'OUTSIDE',
                     'INSIDE .sdata2/.sbss2' if in_sda2 else 'OUTSIDE',
                     'YES' if sda_lo == sdata_addr else 'NO (0x%08X)' % sda_lo))
            ok = ok and in_sda and in_sda2 and sda_lo == sdata_addr
    else:
        print('\nthe SDA pair: NOT DERIVED (%d file-backed section(s) above .bss)' % len(above))
        ok = False


    # ---- the two symbols, DERIVED from the image and the linker script -----------------------
    stack_addr, db_stack_addr, arena_lo, arena_hi = derive(static_end)
    print('\nasm/ldscript.lcf evaluated against the measured static end:')
    print('  _stack_end     = 0x%08X   (bssAddress + bssSize - the end of the static image)' % static_end)
    print('  _stack_addr    = 0x%08X   (_stack_end + 0x10000, 64 KiB main-thread stack)' % stack_addr)
    print('  _db_stack_addr = 0x%08X   (_stack_addr + 0x2000, 8 KiB debugger stack)' % db_stack_addr)
    print('  __ArenaLo      = 0x%08X' % arena_lo)
    print('  __ArenaHi      = 0x%08X   (the linker script\'s own constant)' % arena_hi)
    ok = True
    if bss_addr == REF_BSS_START and static_end == REF_STATIC_END and stack_addr == REF_STACK_ADDR:
        print('  cross-check against the accepted gate (gate_b101_penult_ship.log:'
              ' BSS 0x%08X, stackBase 0x%08X, stackEnd 0x%08X): AGREE on all three'
              % (REF_BSS_START, REF_STACK_ADDR, REF_STATIC_END))
    else:
        ok = False
        print('  cross-check against the accepted gate: DISAGREE'
              '  bss 0x%08X vs 0x%08X ; stackEnd 0x%08X vs 0x%08X ; stackBase 0x%08X vs 0x%08X'
              % (bss_addr, REF_BSS_START, static_end, REF_STATIC_END, stack_addr, REF_STACK_ADDR))

    # ---- the decomp's rebuild, reported so its difference is a number ------------------------
    if os.path.exists(a.elf):
        edata, eentry, esegs = read_elf(a.elf)
        eext = max(v + m for v, f, m, o in esegs)
        print('\nELF (the DECOMP\'S REBUILD, cross-check only): %s, %d PT_LOAD segment(s), entry 0x%08X'
              % (a.elf, len(esegs), eentry))
        print('  extent 0x%08X vs the retail 0x%08X: difference %+d'
              % (eext, static_end, eext - static_end))
        print('  entry %s ; this image is %s the load source'
              % ('AGREES' if eentry == entry else 'DIFFERS',
                 'NOT' if eext != static_end else ''))

    # ---- emit the flat images and the defsym lines ------------------------------------------
    mem1 = bytearray(MEM1_SIZE)
    mem2 = bytearray(MEM2_SIZE)
    for name, addr, size, off in secs:
        blob = ddata[off:off + size]
        if region_of(addr) == 'MEM1':
            mem1[addr - MEM1_BASE:addr - MEM1_BASE + size] = blob
        else:
            mem2[addr - MEM2_BASE:addr - MEM2_BASE + size] = blob
    os.makedirs(os.path.dirname(a.out) or '.', exist_ok=True)
    open(a.out + '.mem1', 'wb').write(bytes(mem1))
    open(a.out + '.mem2', 'wb').write(bytes(mem2))
    print('\nimages -> %s.mem1 (%d B) + %s.mem2 (%d B)' % (a.out, len(mem1), a.out, len(mem2)))

    with open(a.defsym_out, 'w', encoding='utf-8', newline='\n') as f:
        f.write('-Wl,--defsym,_stack_addr=0x%08X\n' % stack_addr)
        f.write('-Wl,--defsym,_stack_end=0x%08X\n' % static_end)
        f.write('-Wl,--defsym,_db_stack_addr=0x%08X\n' % db_stack_addr)
        f.write('-Wl,--defsym,__ArenaLo=0x%08X\n' % arena_lo)
        f.write('-Wl,--defsym,__ArenaHi=0x%08X\n' % arena_hi)
        if sda_base and sda2_base:
            f.write('-Wl,--defsym,_SDA_BASE_=0x%08X\n' % sda_base)
            f.write('-Wl,--defsym,_SDA2_BASE_=0x%08X\n' % sda2_base)
    print('defsym -> %s (%d line(s); _stack_addr/_stack_end and the SDA pair are DERIVED, not '
          'refused)' % (a.defsym_out, 7 if (sda_base and sda2_base) else 5))
    print('\nENTRY 0x%08X' % entry)
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
