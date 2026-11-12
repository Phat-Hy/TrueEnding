"""AP-EX / AP-EY: generate the guest DATA layer for Phase 1's link - one `--defsym` per guest data symbol.

The link of the 990 transformed objects is dominated by guest static data: `lbl_*` symbols AND named
ones (`__GXData`, `IpcBufferHi_8087FC68`, `Scb_807CB600`, ...). They are not rewrites and not a pointer
table: the decompiled tree writes `lbl_8087FEB8[0]`, `*(u32 *)&lbl_8087FEB8`, `(u8 *)&lbl_8087FEB8 + 4`
- every one of which keeps its shape if the SYMBOL IS AT THE GUEST ADDRESS. So the data layer is a
linker script of absolute symbols, and the boot harness has to map MEM1/MEM2 at those addresses.

Measured on this host before writing this (build/guest_map_test.c): `VirtualAlloc((void*)0x80000000,
64 MiB, MEM_RESERVE|MEM_COMMIT)` succeeds and `-Wl,--defsym,lbl_test=0x8087FEB8` lands a symbol inside
that region, read/writable. This tool turns that into the whole list.

    python tools/port_defsym.py --from build/link_undefined.txt --out build/guest_data.ld \
                               [--rsp build/defsym_args.rsp] [--map build/symbols.map]

AN ADDRESS COMES FROM ONE OF THREE PLACES, in this order, and the tool prints which:

  1. the SYMBOL NAME - `lbl_8087FEB8` and the decomp's `<name>_<ADDR>` form (`Scb_807CB600`,
     `PlayRecordCallback_805F7050`, `s_libState_80880120`) carry the guest address;
  2. the SYMBOL MAP (`--map`) - for a name that does not carry its address (`__GXData`, `gTRKState`,
     `_dtors`). The map is the image's own symbol table, not a guess;
  3. NOWHERE - and the tool says so instead of inventing an address. `_stack_addr` / `_stack_end` are
     LINKER-SCRIPT symbols of the original CW build (the stack region), i.e. BOOT PARAMETERS of our
     harness: they are reported as such, not placed at a made-up address.

The identity it prints is `placed + unresolved == the data symbols the link reports`, so a symbol that
silently vanished from the accounting is visible as a number.
"""
import pathlib
import re
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import port_symusage    # AP-EZ: ONE definition of CALLED vs referenced (a prototype is not a call)

NAME = re.compile(r'^lbl_([0-9A-Fa-f]{8})$')
SUFFIXED = re.compile(r'^([A-Za-z_]\w*)_([0-9A-Fa-f]{8})$')
# names that are LINKER-SCRIPT symbols of the original build, not image symbols: the boot harness owns them
BOOT = {'_stack_addr': 'the guest stack base: chosen by the boot harness, not present in the image',
        '_stack_end': 'the guest stack limit: chosen by the boot harness, not present in the image'}


def read_map(path):
    sym = {}
    for line in path.read_text(encoding='utf-8', errors='replace').splitlines():
        p = line.split()
        if len(p) >= 3:
            try:
                sym[p[2]] = int(p[0], 16)
            except ValueError:
                pass
    return sym


def read_tree(src_dir):
    r"""The tree's text, because a symbol's USAGE says whether it is data (place it) or code (needs a
    definition). The symbol map answers 'where is it' for BOTH, and placing a CALLED symbol would make
    the link succeed with a reference to the guest's uncompiled code - a silently wrong binary.

    AP-EZ: the CALLED test now comes from tools/port_symusage.py, because the old
    `re.search(name + r'\s*\(')` matched a PROTOTYPE too - `src/OSMemory.c` declares
    `extern void __OSErrorTable(void);` (wrongly: it is 17 pointers at 0x807CB2B0) and the classifier
    therefore asked for CODE where the answer was an ADDRESS. The corrected identity is printed."""
    return port_symusage.load_tree(src_dir)


def main():
    here = pathlib.Path(__file__).resolve().parent.parent
    srcs = []
    out = here / 'build' / 'guest_data.ld'
    rsp = None
    mapfile = None
    for i, a in enumerate(sys.argv):
        if a == '--from':
            srcs.append(pathlib.Path(sys.argv[i + 1]))
        if a == '--out':
            out = pathlib.Path(sys.argv[i + 1])
        if a == '--rsp':
            rsp = pathlib.Path(sys.argv[i + 1])
        if a == '--map':
            mapfile = pathlib.Path(sys.argv[i + 1])
    srcs = [s for s in srcs if s.exists()]
    if not srcs:
        print('usage: python tools/port_defsym.py --from <undefined-symbols.txt> [--from <more>] '
              '[--out <script>] [--rsp <response-file>] [--map <symbols.map>]')
        return 2

    # AP-EZ: `--from` is REPEATABLE, because the data layer has two sources and neither alone is
    # enough. `build/link_undefined.txt` is the census of record (578 symbols, the identity that has
    # been quoted for two sessions); `build/link_undefined_platform.txt` is the link AFTER the
    # platform layer and is the only place a symbol the LAYER introduced appears - e.g.
    # `WaitingQueue_807D1030`, which `__DVDClearWaitingQueue` writes and no compiled unit mentions.
    # Union, in order, de-duplicated.
    names, seen = [], set()
    for s in srcs:
        for line in s.read_text(encoding='utf-8').splitlines():
            n = line.split('#', 1)[0].strip()      # AP-FG: a list file may carry comments
            if n and n not in seen:
                seen.add(n)
                names.append(n)
    sym = read_map(mapfile) if (mapfile and mapfile.exists()) else {}
    # AP-FA: THE DATA LAYER IS CUMULATIVE, because the census is built from the LINK's undefined
    # lists and a symbol the PORT introduced drops out of those lists the moment it is placed. That
    # is a fixed-point trap, not a convenience: re-running this tool from the lists alone UNPLACED
    # `WaitingQueue_807D1030` (the platform layer's own dependency), and the next link reported it
    # as newly undefined — the same symbol appearing and disappearing depending on the run order.
    # So the previous script is a fourth source: every name it already places stays in the census,
    # and its ADDRESS is recomputed from the name/map exactly as before (so nothing is inherited on
    # trust). `--forget` asks for the pure list-derived census instead.
    if out.exists() and '--forget' not in sys.argv:
        import re as _re
        for line in out.read_text(encoding='utf-8').splitlines():
            m = _re.match(r'PROVIDE\((\w+) = 0x([0-9A-Fa-f]+)\);', line.strip())
            if m and m.group(1) not in seen:
                seen.add(m.group(1))
                names.append(m.group(1))
    tree = read_tree(here / 'port' / 'generated' / 'c_only_be')
    # AP-GI: **AND THE RETAIL TEXT, BECAUSE THE TRANSFORMED TREE CANNOT SPELL A CALL THAT IS AN
    # INSTRUCTION.** `port_split` REMOVES every `asm` body and leaves one comment per body
    # (`/* [port_split] asm function `X` ... removed */`), so a body reached only from another `asm`
    # block is PRESENT in the transformed text as a COMMENT and ABSENT as a call. MEASURED on
    # `main`'s 20 callees: all 20 were classified REFERENCE-ONLY and 13 were placed as data -
    # `PROVIDE(fn_800A5554 = 0x800A5554)` - which is AP-GA's wall one level down: in the native link
    # a CALL to a `--defsym` absolute address is a REL32 that cannot reach 0x8xxxxxxx, so the link
    # truncates instead of failing loudly. The RETAIL text still has the `bl`, so its target set is
    # the second input to the same classifier; every other name's classification is unchanged
    # unless it too is a `bl` target, which would be a name that should never have been data.
    usage = port_symusage.Usage(tree)
    usage.set_asm_text(read_tree(here / 'src'))
    called_set, referenced_set, absent_set = usage.classify(names)
    called_set = set(called_set)
    placed, unresolved, code = [], [], []
    checked, conflicts = [], []
    by_how = {'name': 0, 'suffix': 0, 'map': 0}
    for n in names:
        if n in called_set:
            code.append(n)                     # CALLED: needs a definition, never an address
            continue
        m = NAME.match(n)
        if m:
            placed.append((n, int(m.group(1), 16)))
            by_how['name'] += 1
            continue
        m = SUFFIXED.match(n)
        if m and n not in sym:
            placed.append((n, int(m.group(2), 16)))
            by_how['suffix'] += 1
            # CROSS-CHECK: the map's own entry for the base name must agree with the suffix, or one
            # of the two is wrong and the symbol would be placed at a plausible-looking wrong address
            base = sym.get(m.group(1))
            if base is not None:
                if base == int(m.group(2), 16):
                    checked.append(n)
                else:
                    conflicts.append((n, int(m.group(2), 16), base))
            continue
        if n in sym:
            placed.append((n, sym[n]))
            by_how['map'] += 1
            continue
        unresolved.append(n)

    # a guest data symbol must land in a mapped region; say so rather than emit a script with a hole
    regions = [('MEM1', 0x80000000, 0x80000000 + 64 * 1024 * 1024),
               ('MEM2', 0x90000000, 0x90000000 + 64 * 1024 * 1024)]
    outside = [(n, a) for n, a in placed if not any(lo <= a < hi for _, lo, hi in regions)]
    lines = ['/* GENERATED by tools/port_defsym.py from %s - do not edit.' % ' + '.join(s.as_posix() for s in srcs),
             ' * The guest\'s static data, placed at its GUEST address. The boot harness must map',
             ' * MEM1 at 0x80000000 and MEM2 at 0x90000000 before any of these is dereferenced',
             ' * (measured: VirtualAlloc of MEM1 at 0x80000000 succeeds on Win64).',
             ' * %d symbol(s): %d carry the address in the name (%d lbl_*, %d <name>_<ADDR>), '
             '%d come from the symbol map.' % (len(placed), by_how['name'] + by_how['suffix'],
                                               by_how['name'], by_how['suffix'], by_how['map']),
             ' * NOT placed here (boot parameters, not image symbols): %s */'
             % (', '.join(unresolved) if unresolved else 'none')]
    for n, a in sorted(placed, key=lambda x: (x[1], x[0])):
        lines.append('PROVIDE(%s = 0x%08X);' % (n, a))
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text('\n'.join(lines) + '\n', encoding='utf-8', newline='\n')

    print('guest data layer: %d symbol(s) -> %s' % (len(placed), out))
    print('  census %d = placed %d + CODE (called: needs a definition, NOT an address) %d '
          '+ unresolved %d%s' % (len(names), len(placed), len(code), len(unresolved),
                                 '' if len(placed) + len(code) + len(unresolved) == len(names)
                                 else '   *** DOES NOT ADD UP ***'))
    print('  placed from the NAME %d (lbl_* %d, <name>_<ADDR> %d) + from the MAP %d'
          % (by_how['name'] + by_how['suffix'], by_how['name'], by_how['suffix'], by_how['map']))
    if checked or conflicts:
        print('  suffix cross-check against the map: %d agree, %d CONFLICT' % (len(checked), len(conflicts)))
        for n, a, b in conflicts:
            print('    CONFLICT %-30s name 0x%08X map 0x%08X' % (n, a, b))
    print('  in MEM1: %d ; in MEM2: %d ; outside any mapped region: %d'
          % (sum(1 for _, a in placed if regions[0][1] <= a < regions[0][2]),
             sum(1 for _, a in placed if regions[1][1] <= a < regions[1][2]), len(outside)))
    for n, a in outside[:8]:
        print('   OUTSIDE  %s = 0x%08X' % (n, a))
    if unresolved:
        print('  UNRESOLVED (%d) - a linker script symbol, i.e. a boot parameter, not a guess:'
              % len(unresolved))
        for n in unresolved:
            print('    %-30s %s' % (n, BOOT.get(n, 'not in the symbol map and the name carries no address')))
    if code:
        print('  LEFT FOR THE CODE LAYER (%d): %s%s'
              % (len(code), ', '.join(code[:8]), ' ...' if len(code) > 8 else ''))
    if rsp is not None:
        rsp.parent.mkdir(parents=True, exist_ok=True)
        rsp.write_text('\n'.join('-Wl,--defsym,%s=0x%08X' % (n, a) for n, a in placed) + '\n',
                       encoding='utf-8', newline='\n')
        print('  linker response file -> %s (%d line(s))' % (rsp, len(placed)))
    return 0


if __name__ == '__main__':
    sys.exit(main())
