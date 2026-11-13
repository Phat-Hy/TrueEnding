#!/usr/bin/env python3
"""Price a body by its MECHANISM, not only by its closure - AP-GH (BATCH 32).

`tools/port_chain.py` answers "how many bodies must I write" and `port_code_price.py` answers "how
much dispatch time is this worth". NEITHER answers the question that actually decides whether a body
is one batch or three, and the brief has been guessing at it: `main` has been described since AP-GB as
"1 160 B / 318 asm lines, closure 3 823 bodies, **2.4x the largest body this layer has landed**". The
last clause is FALSE and this tool is what says so - `fn_800910D4` (AP-FX) is 1 456 B / **364**
instructions and `fn_80090C58` (AP-FU) is 1 148 B / 287, so `main` at **1 160 B / 290** is neither the
largest by bytes nor by instructions.

What makes a body expensive is not its size. It is:

  DIRECT CALLS      a `bl` to a name - each one is already native, in the link's gap, or NOWHERE.
  INDIRECT DISPATCH `mtctr rN ; bctrl` (and `bcctr`) - a call whose TARGET IS A REGISTER. The layer
                    models it with `tls_guest_call`, so its price is the case work (a log), not a
                    body; but a body with N of them cannot be transliterated statement-for-statement
                    without deciding, per site, what the register holds.
  THE FRAME         `stmw`/`lmw` (and `stfd`/`stmw` pairs): how many GPRs the body saves. Every landed
                    body so far saves 0-8 and models its frame as a constant; `main` saves 18.
  DATA REFERENCES   every `-NNNNN(r13)` / `(r2)` is a .sdata/.sda21 access, i.e. a symbol the DATA
                    LAYER must place. The count is the census's delta, and the split says which are
                    already placed.

USAGE: python tools/port_body_price.py <symbol> [<symbol> ...]
       python tools/port_body_price.py --calibrate      three LANDED bodies + main
"""
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CONFIG = os.path.join(ROOT, 'config', 'symbols.txt')
MAP = os.path.join(ROOT, 'build', 'symbols.map')
UNDEF = os.path.join(ROOT, 'build', 'link_undefined_platform.txt')
NATIVE = os.path.join(ROOT, 'build', 'native.exe')
# THE TOOLCHAIN'S `nm`, NOT THE PATH'S - `tools/w64devkit/bin/nm.exe`, exactly as
# `port_host_names.py` and `port_entry_chain.py` do it. MEASURED THE HARD WAY: the first version of
# this tool called `nm` and caught OSError into an EMPTY SET, so EVERY callee of EVERY body read
# "NEITHER" - `strlen` and `strcpy` included - and the summary still looked like a measurement. An
# instrument that degrades to silence is worse than one that fails (trap (XXXX)'s family, and the same
# shape as AP-GG's own mutation that crashed instead of differing).
NM = os.path.join(ROOT, 'tools', 'w64devkit', 'bin', 'nm.exe')
DEFSYM = os.path.join(ROOT, 'port', 'defsym_extra.txt')

SDA_BASE = 0x808856C0     # _SDA_BASE_  (r13)
SDA2_BASE = 0x808885A0    # _SDA2_BASE_ (r2)

CALIBRATE = ['atn_HUD_projectWorldPoints', 'fn_800910D4', 'atn_Lockon_updateTargetTextures', 'main']


def config_symbols():
    """`config/symbols.txt` - the decomp's OWN linker config, which is the address table (AP-GF)."""
    out = {}
    pat = re.compile(r'^\s*([A-Za-z_][A-Za-z0-9_]*)\s*=\s*\.(\w+):0x([0-9A-Fa-f]+);\s*//.*?size:0x([0-9A-Fa-f]+)')
    for line in open(CONFIG, encoding='utf-8', errors='replace'):
        m = pat.match(line)
        if m:
            out[m.group(1)] = (int(m.group(3), 16), int(m.group(4), 16), m.group(2))
    return out


def map_symbols():
    """`build/symbols.map` is `addr size name` - THREE fields (trap (CC))."""
    out = {}
    if os.path.exists(MAP):
        for line in open(MAP, encoding='utf-8', errors='replace'):
            f = line.split()
            if len(f) >= 3:
                try:
                    out[int(f[0], 16)] = (f[2], int(f[1], 16))
                except ValueError:
                    pass
    return out


def undefined_gap():
    names = set()
    if os.path.exists(UNDEF):
        for line in open(UNDEF, encoding='utf-8', errors='replace'):
            f = line.split()
            if f:
                names.add(f[0])
    return names


def native_symbols():
    """The names `build/native.exe` DEFINES - the `--defined-only` set, so a `bl` to one is native.

    IT MUST NOT RETURN AN EMPTY SET SILENTLY. If the binary or the toolchain's `nm` is missing, every
    callee of every body would read "NEITHER" and the summary would still look measured.
    """
    if not os.path.exists(NATIVE):
        print('port_body_price: %s is missing - run `python tools/port_native_link.py` first '
              '(an empty native set would make every callee read NEITHER)' % NATIVE)
        raise SystemExit(2)
    if not os.path.exists(NM):
        print('port_body_price: %s is missing - the toolchain nm is how a callee is known to be native'
              % NM)
        raise SystemExit(2)
    p = subprocess.run([NM, '--defined-only', NATIVE], capture_output=True, text=True,
                       errors='replace')
    out = set()
    for line in (p.stdout or '').splitlines():
        f = line.split()
        if len(f) >= 3:
            out.add(f[2])
    if not out:
        print('port_body_price: `nm --defined-only %s` named nothing - refusing to report' % NATIVE)
        raise SystemExit(2)
    return out


def resolve(name, cfg, smap):
    if name in cfg:
        a, sz, sec = cfg[name]
        return a, sz, 'config'
    m = re.fullmatch(r'fn_([0-9A-Fa-f]{8})', name)
    if m:
        a = int(m.group(1), 16)
        if a in smap:
            return a, smap[a][1], 'map'
        return a, 0, 'name'
    m = re.fullmatch(r'(\w+)_([0-9A-Fa-f]{8})', name)
    if m:
        base = m.group(1)
        a = int(m.group(2), 16)
        if base in cfg and cfg[base][0] == a:
            return a, cfg[base][1], 'config-base'
        return a, 0, 'name'
    if name in smap:
        pass
    for a, (n, sz) in smap.items():
        if n == name:
            return a, sz, 'map'
    return None, 0, 'NOT-FOUND'


def resolve_operand(opnd, cfg, smap):
    """An `asm` operand's SYMBOL -> absolute guest address, or None.

    **AP-HC**: the retail renders an absolute-address pair as `lis rX, <high>` + `addi rX, rX, <low>`,
    so the SYMBOL never appears in the stream - which is why the `.sda21`-only detector above saw one
    address in a body that touches seven. The decomp's `asm` block does name them (`lbl_807C709C@ha`,
    `dungeon_destroyContext@l`), and `config/symbols.txt` is the table that resolves those names.
    Accepts `name`, `name@ha`, `name@h`, `name@l`, and `lbl_<hex>`.
    """
    t = opnd.strip()
    t = re.sub(r'@(ha|h|l)$', '', t)
    m = re.fullmatch(r'lbl_([0-9A-Fa-f]{8})', t)
    if m:
        return int(m.group(1), 16)
    if t in cfg:
        return cfg[t][0]
    for a, (n, _sz) in smap.items():
        if n == t:
            return a
    return None


def retail_text(addr, size):
    p = subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'port_retail.py'),
                        hex(addr), str(size), '--follow'],
                       cwd=ROOT, capture_output=True, text=True, errors='replace')
    return (p.stdout or '') + (p.stderr or '')


def price(name, cfg, smap, gap, native, placed, rev):
    addr, size, prov = resolve(name, cfg, smap)
    if addr is None:
        print('%s: NOT FOUND in config/symbols.txt or symbols.map' % name)
        return None
    head = None
    for line in retail_text(addr, size).splitlines():
        if 'instruction(s)' in line:
            head = line.strip()
            break
    body = {}
    for line in retail_text(addr, size).splitlines():
        f = line.split()
        if len(f) >= 2 and re.fullmatch(r'[0-9A-Fa-f]{8}', f[0]):
            body[int(f[0], 16)] = line
    insns = sorted(body)

    def candidates(t):
        """THE ALIAS RULE (trap (IIII)): one address has MANY names. `bl 0x80091684` is `fn_80091684`
        in `symbols.map` and `atn_Model_updateMatrices` in `config/symbols.txt`, and the PORT defines
        the latter - so a verdict on ONE name is wrong half the time. MEASURED: the first version
        matched the map's name only, and every landed body read 0 already-native."""
        s = set(rev.get(t, ()))
        s.add('fn_%08X' % t)
        return s

    def is_native(t):
        return any(c in native for c in candidates(t))

    def is_gap(t):
        return any(c in gap for c in candidates(t))

    direct = []
    indirect = []
    saved = []
    data = []
    for a in insns:
        line = body[a]
        rest = line[9:].strip()      # the renderer pads the address column: `8009F52C  bl   ...`
        op = rest.split()[0] if rest.split() else '?'
        if op in ('bl', 'bla'):
            m = re.match(r'bl[a]?\s+0x([0-9A-Fa-f]{8})', rest)
            if m:
                direct.append((a, int(m.group(1), 16)))
        if op in ('bctrl', 'bcctrl', 'bcctr'):
            indirect.append((a, op))
        if op in ('stmw', 'lmw'):
            m = re.search(r'r(\d+)\s*,', rest)
            if m:
                saved.append((op, int(m.group(1))))
        for m in re.finditer(r'(-?\d+)\(r(13|2)\)', rest):
            data.append((a, int(m.group(1)), int(m.group(2))))

    gap_hits = sorted({t for (_a, t) in direct if is_gap(t)})
    nat_hits = sorted({t for (_a, t) in direct if is_native(t) and not is_gap(t)})
    unk = sorted({t for (_a, t) in direct if not is_gap(t) and not is_native(t)})
    dnames = []
    for (a, off, base) in data:
        ea = (SDA_BASE if base == 13 else SDA2_BASE) + off
        nm = smap.get(ea, ('?', 0))[0]
        dnames.append((ea, nm, nm in placed or ('lbl_%08X' % ea) in placed))

    save_lo = min((r for (op, r) in saved if op == 'stmw'), default=None)

    print('=== %s ===' % name)
    print('  address 0x%08X (%s), %d byte(s), %d instruction(s)' % (addr, prov, size, len(insns)))
    if head:
        print('  %s' % head)
    print('  DIRECT `bl`: %d site(s) to %d distinct target(s) - already native %d / in the link gap %d'
          ' / NEITHER %d' % (len(direct), len({t for (_a, t) in direct}),
                             len(nat_hits), len(gap_hits), len(unk)))
    for t in nat_hits:
        print('    NATIVE  0x%08X  %s' % (t, '/'.join(sorted(candidates(t)))))
    for t in gap_hits:
        print('    GAP     0x%08X  %s' % (t, '/'.join(sorted(candidates(t)))))
    for t in unk:
        print('    NEITHER 0x%08X  %s' % (t, '/'.join(sorted(candidates(t)))))
    print('  INDIRECT DISPATCH: %d site(s)' % len(indirect))
    for (a, op) in indirect:
        print('    %08X  %s' % (a, op))
    if save_lo is not None:
        print('  THE FRAME: stmw r%d -> %d GPR(s) saved (r%d..r31)' % (save_lo, 32 - save_lo, save_lo))
    else:
        print('  THE FRAME: no stmw')
    seen = set()
    uniq = []
    for (ea, nm, isplaced) in dnames:
        if ea in seen:
            continue
        seen.add(ea)
        uniq.append((ea, nm, isplaced))
    print('  DATA REFERENCES: %d site(s), %d distinct address(es), %d NOT placed'
          % (len(dnames), len(uniq), sum(1 for (_e, _n, p) in uniq if not p)))
    for (ea, nm, isplaced) in sorted(uniq):
        print('    %08X  %-28s %s' % (ea, nm, 'placed' if isplaced else 'UNPLACED'))
    # **AP-HC: A DATA REFERENCE IS NOT ONLY AN `-N(r13)` / `(r2)` ACCESS.** The line above sees the
    # `.sdata`/`.sda21` forms only, which is what THIS TOOL has always reported - and on `mem_realloc`
    # that read **2 sites / 1 distinct** for a body that addresses **SEVEN** distinct globals, because
    # the other six are formed as `lis rX, <high>` + `addi rX, rX, <low>` (the general absolute-address
    # idiom) and this detector never looked at them. **A body that reads and writes a whole global
    # struct was priced as if it touched one word.**
    #
    # THE ADDRESS IS COMPUTED, NOT LOOKED UP: the retail stream carries NO symbol for these (only the
    # decomp's `asm` block does), so this tracks the register set by each `lis` and forms
    # `high << 16 + sign_extend(low)` at every consumer. That is the ISA's own arithmetic and it is why
    # `lis r5, 32888` + `addi r5, r5, -31336` comes back as 0x80778598 and not as 0x80778598 -+ 0x8000:
    # **`@ha` is the ADJUSTED half and `addi` SIGN-EXTENDS the low one**, which is the pair's contract.
    # Interior offsets (`addi r3, r31, 0x138`) are deliberately NOT reported: they are fields of a
    # struct whose own base is already in the set, and counting them would turn one global into twenty.
    abs_addrs = []
    pending = {}
    for a in insns:
        rest = body[a][9:].strip()
        m = re.match(r'lis\s+(r\d+)\s*,\s*(-?\d+)$', rest)
        if m:
            pending[m.group(1)] = (int(m.group(2)) & 0xFFFF) << 16
            continue
        m = re.match(r'(addi|addis|ori)\s+(r\d+)\s*,\s*(r\d+)\s*,\s*(-?\d+)$', rest)
        if m:
            base = pending.get(m.group(3))
            if base is not None:
                imm = int(m.group(4))
                if m.group(1) == 'ori':
                    v = (base + (imm & 0xFFFF)) & 0xFFFFFFFF
                elif m.group(1) == 'addis':
                    v = (base + ((imm & 0xFFFF) << 16)) & 0xFFFFFFFF
                else:
                    v = (base + (imm - 0x10000 if imm >= 0x8000 else imm)) & 0xFFFFFFFF
                pending[m.group(2)] = v
                abs_addrs.append((a, v))
            continue
        for m in re.finditer(r'(-?\d+)\((r\d+)\)', rest):
            base = pending.get(m.group(2))
            if base is None:
                continue
            imm = int(m.group(1))
            abs_addrs.append((a, (base + (imm - 0x10000 if imm >= 0x8000 else imm)) & 0xFFFFFFFF))
    abseen = set()
    abuniq = []
    for (_a, ea) in abs_addrs:
        # A GLOBAL, not an interior field: the address has to BE a symbol's address.
        if ea in abseen or ea not in smap:
            continue
        abseen.add(ea)
        abuniq.append((ea, smap[ea][0]))
    abunpl = 0
    if abuniq:
        print('  ABSOLUTE ADDRESSES formed by `lis` + `addi` (NOT seen by the line above): %d distinct'
              % len(abuniq))
        for (ea, nm) in sorted(abuniq):
            good = (nm in placed) or (('lbl_%08X' % ea) in placed)
            if not good:
                abunpl += 1
            print('    %08X  %-28s %s' % (ea, nm, 'placed' if good else 'UNPLACED'))
        total = set(e for (e, _n) in abuniq) | set(e for (e, _n, _p) in uniq)
        print('  -> this body touches %d distinct data address(es) in TOTAL, %d of them NOT placed'
              % (len(total), abunpl + sum(1 for (_e, _n, p) in uniq if not p)))
    return {'insns': len(insns), 'calls': len({t for (_a, t) in direct}),
            'gap': len(gap_hits), 'neither': len(unk), 'indirect': len(indirect),
            'saved': 0 if save_lo is None else 32 - save_lo,
            'unplaced': abunpl + sum(1 for (_e, _n, p) in uniq if not p)}


def main(argv):
    cfg = config_symbols()
    smap = map_symbols()
    gap = undefined_gap()
    native = native_symbols()
    placed = set()
    if os.path.exists(DEFSYM):
        for line in open(DEFSYM, encoding='utf-8', errors='replace'):
            if line.strip() and not line.startswith('#'):
                placed.add(line.strip())
    for line in open(os.path.join(ROOT, 'build', 'defsym_args.rsp'), encoding='utf-8',
                     errors='replace') if os.path.exists(os.path.join(ROOT, 'build', 'defsym_args.rsp')) else []:
        # 5c.46 AP-GM (QQQQQ): THE `-Wl,` PREFIX WAS MISSING FROM THIS PATTERN, so `re.match` - which
        # anchors at position 0 - never matched ONE line of the response file it was reading.
        # `port_defsym.py` writes every line as `-Wl,--defsym,NAME=0xADDR`, so the placed set was
        # `port/defsym_extra.txt` ALONE: "unplaced" meant "no code-layer batch has introduced it".
        # MEASURED after the fix: `atn_Model_updateAnimation` reads 11 unplaced, not 15; `fn_80615400`
        # reads 0, not 1; `fn_800BDB40` reads 0, not 1. The tool's own `--calibrate` is UNCHANGED (all
        # four bodies read 0) - because those four are exactly the bodies whose symbols a code-layer
        # batch introduced, i.e. the calibration could not see the defect it was calibrated against.
        m = re.match(r'(?:-Wl,)?--defsym[=,]\s*(\w+)', line.strip())
        if m:
            placed.add(m.group(1))

    rev = {}
    for n, (a, _sz, _sec) in cfg.items():
        rev.setdefault(a, set()).add(n)
    for a, (n, _sz) in smap.items():
        rev.setdefault(a, set()).add(n)

    names = CALIBRATE if (not argv or argv[0] == '--calibrate') else argv
    rows = []
    for n in names:
        p = price(n, cfg, smap, gap, native, placed, rev)
        if p:
            rows.append((n, p))
        print('')
    if len(rows) > 1:
        print('=== the price of a body is its MECHANISM, not its size ===')
        print('%-32s %6s %6s %5s %6s %8s %9s'
              % ('body', 'insns', 'bltgt', 'gap', 'indir', 'GPRsaved', 'unplaced'))
        for n, p in rows:
            print('%-32s %6d %6d %5d %6d %8d %9d'
                  % (n, p['insns'], p['calls'], p['gap'], p['indirect'], p['saved'], p['unplaced']))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
