"""5c.46 AP-FC: THE QUEUE AS A DEPENDENCY GRAPH, MEASURED - boot order, layers, and the READY SET.

`tools/port_code_price.py` ranks the missing CODE symbols by MEASURED RUNTIME SHARE, and that is the
right ranking for "which function is worth the most". It is the WRONG ranking for "what can be
written next", because the queue is a graph: a body that calls another missing body cannot be
finished before it, and the brief says so in words ("the queue is a dependency graph near its top,
not a flat list"). This tool measures the graph instead of asserting it, from two independent
readings of the retail text:

  1. the CHUNKS - `build/recomp/generated/chunks/*.c` carry one `// <addr>: <mnemonic> ...` line per
     retail instruction (459 files, 504 MB), so `bl 0x<target>` / `bla 0x<target>` / a tail `b
     0x<target>` is a call edge, and an edge whose SOURCE falls inside a symbol's body range is a
     callee of that symbol;
  2. the SYMBOL tables - `build/symbols.map` (39 941 retail symbols WITH SIZES, so a body range is a
     fact and not an inference) and, for the names the map does not carry, the decomp rebuild's
     ELF symtab (`build/SLSEXJ/main.elf`, 46 087 entries).

What it prints, and why each line is a decision:

  * THE READY SET - the missing symbols with NO callee among the missing. That is the batch list,
    and its size is the honest answer to "how much can one session finish".
  * THE BLOCKED SET - everything else, with the blocking callee NAMED. A symbol blocked by exactly
    one other is one transliteration away; a symbol blocked by six is a chain.
  * BOOT ORDER - BFS layers from the retail entry `0x80004050`, i.e. how many calls deep each
    missing symbol is. Item (d) needs the entry path first, and a share ranking cannot say which
    symbols are on it.
  * THE ADDRESS CROSS-CHECK - of the missing symbols, how many have an address that the retail text
    ACTUALLY CALLS. A name whose address is never called and never calls is a suspect derivation,
    and this is the second derivation that catches it (AP-FA's `NEWLY undefined` shape).

Usage:
    python tools/port_boot_order.py                    # the graph, the ready/blocked sets, boot order
    python tools/port_boot_order.py --ready 30         # the top 30 of the ready set
    python tools/port_boot_order.py --path fn_805ED2C0 # the call chain from the entry to one symbol
    python tools/port_boot_order.py --layers 6         # the boot slice, layer by layer
"""
import argparse
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CHUNKS = os.path.join(ROOT, 'build', 'recomp', 'generated', 'chunks')
SYMMAP = os.path.join(ROOT, 'build', 'symbols.map')
ELF = os.path.join(ROOT, 'build', 'SLSEXJ', 'main.elf')
UNDEF = os.path.join(ROOT, 'build', 'link_undefined_platform.txt')
INVENTORY = os.path.join(ROOT, 'port', 'generated', 'asm_inventory.tsv')

INSN = re.compile(r'^\s*//\s*([0-9A-Fa-f]{8}):\s*([a-z0-9_.]+)\s*(.*?)\s*$')
TARGET = re.compile(r'0x([0-9A-Fa-f]{8})')
ENTRY = 0x80004050


def read_symbol_map():
    """name -> (addr, size). The retail map, and it carries SIZES, which is what makes a body range
    a fact instead of a guess."""
    out = {}
    if not os.path.exists(SYMMAP):
        return out
    for line in open(SYMMAP, encoding='utf-8', errors='replace'):
        f = line.split()
        if len(f) >= 3:
            try:
                out[f[2]] = (int(f[0], 16), int(f[1], 16))
            except ValueError:
                continue
    return out


def read_decomp_symbols():
    """name -> (addr, size) from `config/symbols.txt` - THE DECOMP'S OWN LINKER CONFIG (AP-GF).

    It carries 18 173 `.text` symbols WITH SIZES, so it resolves the decomp's names without the rebuild
    ELF and without the guesswork that made AP-FC mark 14 addresses UNVERIFIED: MEASURED, the ELF put
    `atn_HUD_projectWorldPoints` at 0x8009DE28 (another function) and `PlayRecordCallback_805F7050` at
    0x805F09A0, while this file has 0x8009F4AC and 0x805F7050 - and both of those are also where the
    runner's coverage census and a 119-of-119 retail instruction diff put them."""
    out = {}
    p = os.path.join(ROOT, 'config', 'symbols.txt')
    if not os.path.exists(p):
        return out
    for line in open(p, encoding='utf-8', errors='replace'):
        m = re.match(r'\s*([A-Za-z_$][\w$]*)\s*=\s*\.(\w+):0x([0-9A-Fa-f]+)\s*;(.*)$', line)
        if not m:
            continue
        sz = re.search(r'size:\s*0x([0-9A-Fa-f]+)', m.group(4))
        out[m.group(1)] = (int(m.group(3), 16), int(sz.group(1), 16) if sz else 0)
    return out


def read_elf_symtab():
    """name -> (addr, size) from the ELF's SHT_SYMTAB. The LAST reading, not the first: the ELF is
    the decomp's REBUILD, so an address from here is only trusted when it cross-checks (see the
    `--path` output and `port_code_price.py`'s own note)."""
    out = {}
    if not os.path.exists(ELF):
        return out
    d = open(ELF, 'rb').read()
    if d[:4] != b'\x7fELF' or d[4] != 1:
        return out
    # a PowerPC ELF is BIG-ENDIAN (EI_DATA == 2); the first version of this read every field
    # little-endian and got an `e_shoff` of 1 884 135 176 out of a 10 MB file.
    en = '>' if d[5] == 2 else '<'
    e_shoff = struct.unpack_from(en + 'I', d, 0x20)[0]
    e_shentsize = struct.unpack_from(en + 'H', d, 0x2E)[0]
    e_shnum = struct.unpack_from(en + 'H', d, 0x30)[0]
    for i in range(e_shnum):
        off = e_shoff + i * e_shentsize
        sh_type = struct.unpack_from(en + 'I', d, off + 4)[0]
        if sh_type != 2:                      # SHT_SYMTAB
            continue
        sh_offset, sh_size = struct.unpack_from(en + 'II', d, off + 0x10)
        sh_link = struct.unpack_from(en + 'I', d, off + 0x18)[0]
        str_off = struct.unpack_from(en + 'I', d, e_shoff + sh_link * e_shentsize + 0x10)[0]
        n = sh_size // 16
        for k in range(n):
            base = sh_offset + k * 16
            st_name, st_value, st_size = struct.unpack_from(en + 'III', d, base)
            if st_name == 0 or st_value == 0:
                continue
            end = d.index(b'\0', str_off + st_name)
            name = d[str_off + st_name:end].decode('ascii', 'replace')
            if name and name not in out:
                out[name] = (st_value, st_size)
    return out


def read_missing():
    """The missing CODE symbols, in the order the link printed them (a list, so the tool does not
    depend on `port_code_price.py`'s ranking - the two are cross-checked, not chained)."""
    if not os.path.exists(UNDEF):
        return []
    seen, out = set(), []
    for line in open(UNDEF, encoding='utf-8', errors='replace'):
        n = line.strip()
        if n and n not in seen:
            seen.add(n)
            out.append(n)
    return out


def read_share():
    """symbol -> measured share, from the port's own ASM inventory (15 499 functions)."""
    out = {}
    if not os.path.exists(INVENTORY):
        return out
    for line in open(INVENTORY, encoding='utf-8', errors='replace'):
        f = line.rstrip('\n').split('\t')
        if len(f) >= 6:
            try:
                out[f[1]] = float(f[5])
            except ValueError:
                pass
    return out


def read_graph():
    """(edges, tails) - `edges[src] = set(target)` for bl/bla, `tails[src]` for a tail `b`."""
    edges, tails = {}, {}
    files = sorted(f for f in os.listdir(CHUNKS) if f.endswith('.c'))
    for fn in files:
        path = os.path.join(CHUNKS, fn)
        with open(path, encoding='utf-8', errors='replace') as fh:
            for line in fh:
                if '//' not in line:
                    continue
                m = INSN.match(line)
                if not m:
                    continue
                mnem = m.group(2)
                if mnem not in ('bl', 'bla', 'b', 'bc', 'bcl', 'bclr', 'bctrl', 'blrl', 'bctr'):
                    continue
                mt = TARGET.search(m.group(3))
                if not mt:
                    continue
                src = int(m.group(1), 16)
                dst = int(mt.group(1), 16)
                if mnem in ('bl', 'bla'):
                    edges.setdefault(src, set()).add(dst)
                elif mnem == 'b':
                    tails.setdefault(src, set()).add(dst)
    return edges, tails


def body_callees(addr, size, edges, tails):
    """Every call target whose SOURCE lies inside [addr, addr+size)."""
    out = set()
    end = addr + max(size, 4)
    for src, targets in edges.items():
        if addr <= src < end:
            out |= targets
    for src, targets in tails.items():
        if addr <= src < end:
            out |= targets
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--ready', type=int, default=15, help='how many of the ready set to print')
    ap.add_argument('--blocked', type=int, default=12, help='how many blocked ones to print')
    ap.add_argument('--layers', type=int, default=4, help='how many BFS layers to print')
    ap.add_argument('--path', default=None, help='print the call chain from the entry to a symbol')
    ap.add_argument('--entry', default=None, help='entry address (default 0x80004050)')
    ap.add_argument('--addr', action='append', default=None,
                    help='name=0xADDR : override a derived address (repeatable)')
    a = ap.parse_args()
    entry = int(a.entry, 16) if a.entry else ENTRY

    sym = read_symbol_map()
    dec = read_decomp_symbols()
    elf = read_elf_symtab()
    missing = read_missing()
    share = read_share()
    print('symbols: map %d, ELF symtab %d' % (len(sym), len(elf)))
    print('missing CODE symbols: %d' % len(missing))

    edges, tails = read_graph()
    callers = {}
    for src, targets in edges.items():
        for t in targets:
            callers.setdefault(t, set()).add(src)
    print('retail text: %d call site address(es), %d tail-jump address(es), %d distinct call '
          'target(s)' % (len(edges), len(tails), len(callers)))

    # ---- resolve the missing set to addresses (map first, ELF only as the fallback) -------------
    # 5c.46 AP-FC: the NAME wins, then the MAP, and the ELF symtab is the LAST resort and is
    # MARKED - it is the decomp's REBUILD, 73 460 B smaller than the retail image, so its text
    # addresses are its own layout. `tools/port_bytes.py` measures how wrong they can be: of 10
    # ELF-addressed symbols whose bytes could be matched, 4 came back RETARGETED, and one more
    # (`town_updateInteractionPoints`) was proven wrong by call order in `dtor_80084684`'s body.
    # An ELF-derived address is therefore printed as UNVERIFIED and `--addr name=0xADDR` overrides it.
    override, tsv_addr = {}, {}
    # `tools/port_bytes.py --write build/retail_addr.tsv` records every symbol's address WITH its
    # provenance and its byte verdict; when that file exists it is the FIRST source, so a correction
    # (a RETARGET, or a call-order derivation like town_updateInteractionPoints) is consumed instead
    # of re-typed. The address is never invented: `port_bytes.py` writes only what it derived.
    tsvin = os.path.join(ROOT, 'build', 'retail_addr.tsv')
    if os.path.exists(tsvin):
        for line in open(tsvin, encoding='utf-8', errors='replace'):
            if line.startswith('#') or not line.strip():
                continue
            f = line.split('\t')
            if len(f) >= 3:
                # AP-GF: A VERDICT OF NOT-FOUND IS NOT A CORRECTION. The tsv carried
                # `8009DE28 01DC atn_HUD_projectWorldPoints elf NOT-FOUND` - the byte derivation had
                # SAID it could not verify the address - and this file preferred it over everything,
                # so the one artifact that recorded its own doubt was the one that poisoned the
                # address. A row is an OVERRIDE only if the derivation actually verified it; an
                # unverified row is skipped and the config/map/name chain decides.
                verdict = f[4].strip() if len(f) >= 5 else ''
                if verdict in ('AGREE', 'RETARGET', 'BYTES', ''):
                    tsv_addr[f[2].strip()] = int(f[0], 16)
    for spec in (a.addr or []):
        nm, _, val = spec.partition('=')
        override[nm.strip()] = int(val.strip(), 16)

    resolved, unresolved, prov = {}, [], {}
    for n in missing:
        if n in override:
            size = (sym.get(n) or elf.get(n) or (0, 0))[1]
            resolved[n], prov[n] = (override[n], size), 'override'
            continue
        m = re.match(r'^(.+)_([0-9A-Fa-f]{8})$', n)
        if m and not n.startswith('lbl_'):
            size = (sym.get(n) or elf.get(n) or (0, 0))[1]
            resolved[n], prov[n] = (int(m.group(2), 16), size), 'name'
        elif n in sym:
            resolved[n], prov[n] = sym[n], 'map'
        elif n in dec:
            # AP-GF: the decomp's OWN config, before the rebuild's ELF - and it is not "UNVERIFIED"
            # in the sense AP-FC meant: it carries a size, and `port_code_price.py --check-addresses`
            # tests that the word at addr+size-4 is a `blr`.
            resolved[n], prov[n] = dec[n], 'config'
        elif n in elf:
            resolved[n], prov[n] = elf[n], 'elf'
        else:
            unresolved.append(n)
    for n in list(resolved):
        if n in tsv_addr and tsv_addr[n] != resolved[n][0]:
            resolved[n] = (tsv_addr[n], resolved[n][1])
            prov[n] = prov[n] + '->tsv'
    counts = {}
    for n in prov:
        counts[prov[n]] = counts.get(prov[n], 0) + 1
    print('missing resolved to an address: %d (%s) ; unresolved %d'
          % (len(resolved), ' / '.join('%s %d' % (k, counts[k]) for k in sorted(counts)),
             len(unresolved)))
    n_elf = sum(v for k, v in counts.items() if k.startswith('elf'))
    if n_elf:
        print('  WARNING: %d address(es) come from the DECOMP REBUILD symtab and are UNVERIFIED '
              '(see tools/port_bytes.py); their graph status is not a measurement' % n_elf)
    if unresolved:
        print('  unresolved: %s' % ', '.join(unresolved[:12]))

    miss_addr = {}
    for n, (addr, size) in resolved.items():
        miss_addr[addr] = n
    miss_set = set(resolved)

    # ---- the graph, per missing symbol ---------------------------------------------------------
    callees, blocked_by = {}, {}
    for n, (addr, size) in resolved.items():
        cs = body_callees(addr, size, edges, tails)
        callees[n] = cs
        blockers = set()
        for t in cs:
            if t in miss_addr:
                blockers.add(miss_addr[t])
        blocked_by[n] = blockers

    ready = [n for n in resolved if not blocked_by[n]]
    blocked = [n for n in resolved if blocked_by[n]]
    total_share = sum(share.get(n, 0.0) for n in resolved)
    ready_share = sum(share.get(n, 0.0) for n in ready)
    print('\n=== the dependency graph ===')
    print('  READY (no callee among the missing)  : %d symbol(s), %.3f %% of measured runtime'
          % (len(ready), ready_share))
    print('  BLOCKED (>=1 missing callee)         : %d symbol(s), %.3f %% of measured runtime'
          % (len(blocked), total_share - ready_share))
    print('  callee edges inside the missing set  : %d'
          % sum(len(v) for v in blocked_by.values()))

    ready.sort(key=lambda n: -share.get(n, 0.0))
    print('\n  the READY set, by measured share:')
    for n in ready[:a.ready]:
        addr, size = resolved[n]
        print('    %-28s %7.3f %%  %5d B  %d call target(s)' %
              (n, share.get(n, 0.0), size, len(callees[n])))
    if len(ready) > a.ready:
        print('    ... %d more' % (len(ready) - a.ready))

    blocked.sort(key=lambda n: -share.get(n, 0.0))
    print('\n  the BLOCKED set, by measured share, with the blocking callee(s) named:')
    for n in blocked[:a.blocked]:
        print('    %-28s %7.3f %%  blocked by %s'
              % (n, share.get(n, 0.0), ', '.join(sorted(blocked_by[n]))))

    # ---- boot order: BFS over FUNCTIONS from the retail entry ----------------------------------
    starts = sorted(set([a for a, _ in resolved.values()] +
                        [a for a, sz in sym.values() if sz] + [a for a, sz in elf.values() if sz]))
    import bisect

    def sym_at(addr):
        i = bisect.bisect_right(starts, addr) - 1
        return starts[i] if i >= 0 else None

    # fold every call edge onto the FUNCTION it sits inside, once, then BFS over functions
    fcall, ftail = {}, {}
    for src, targets in edges.items():
        f = sym_at(src)
        if f is not None:
            fcall.setdefault(f, set()).update(targets)
    for src, targets in tails.items():
        f = sym_at(src)
        if f is not None:
            ftail.setdefault(f, set()).update(targets)

    entry_fn = sym_at(entry) or entry
    layer = {entry_fn: 0}
    frontier = [entry_fn]
    while frontier:
        nxt = []
        for fn_start in frontier:
            for t in fcall.get(fn_start, ()):             # a CALL continues the boot path
                g = sym_at(t) or t
                if g not in layer:
                    layer[g] = layer[fn_start] + 1
                    nxt.append(g)
            for t in ftail.get(fn_start, ()):             # a tail jump stays at the same depth
                g = sym_at(t) or t
                if g not in layer:
                    layer[g] = layer[fn_start]
                    nxt.append(g)
        frontier = nxt
    print('\n=== boot order (BFS from 0x%08X) ===' % entry)
    print('  %d address(es) reachable, %d distinct call edge(s) walked' % (len(layer), len(edges)))
    on_path = sorted(((layer[addr], n) for addr, n in miss_addr.items() if addr in layer))
    off_path = [n for addr, n in miss_addr.items() if addr not in layer]
    print('  of the missing: %d are on the entry path, %d are not (threads, callbacks, '
          'interrupt handlers)' % (len(on_path), len(off_path)))
    if on_path:
        print('  deepest on the entry path: %s (layer %d)' % (on_path[-1][1], on_path[-1][0]))
        depth_share = {}
        for d, n in on_path:
            depth_share[d] = depth_share.get(d, 0.0) + share.get(n, 0.0)
        for d in sorted(depth_share):
            if d >= a.layers:
                continue
            names = [n for dd, n in on_path if dd == d]
            print('    layer %2d: %3d symbol(s), %.3f %% : %s'
                  % (d, len(names), depth_share[d], ', '.join(names[:8]) +
                     (' ...' if len(names) > 8 else '')))
        if on_path[-1][0] >= a.layers:
            rest = [n for dd, n in on_path if dd >= a.layers]
            print('    layer %2d+: %3d symbol(s) deeper' % (a.layers, len(rest)))

    # ---- the address cross-check: is each missing address actually CALLED? ----------------------
    called = [n for n, (addr, _) in resolved.items() if addr in callers]
    print('\n=== address cross-check (a SECOND derivation of the 177) ===')
    print('  addresses that the retail text CALLS      : %d of %d' % (len(called), len(resolved)))
    print('  addresses the entry path actually REACHES : %d of %d' % (len(on_path), len(resolved)))
    silent = [n for n in resolved if resolved[n][0] not in callers]
    if silent:
        print('  never called anywhere (a vector, a thread entry, or a suspect address): %d : %s'
              % (len(silent), ', '.join(sorted(silent)[:10])))

    # ---- one path ------------------------------------------------------------------------------
    if a.path:
        n = a.path
        if n not in resolved:
            print('\n%s is not in the missing set' % n)
            return 1
        target = resolved[n][0]
        if target not in layer:
            print('\n%s (0x%08X) is NOT on the entry path' % (n, target))
            return 0
        # walk back through the callers that produced the layer, preferring the shallowest
        chain, cur, guard = [target], target, 0
        while cur != entry and guard < 256:
            guard += 1
            cands = [c for c in callers.get(cur, ()) if c in layer and layer[c] + 1 == layer[cur]]
            if not cands:
                cands = [c for c in callers.get(cur, ()) if c in layer]
            if not cands:
                break
            cands.sort()
            cur = cands[0]
            chain.append(cur)
        chain.reverse()
        print('\n=== the call chain to %s (layer %d) ===' % (n, layer[target]))
        for depth, addr in enumerate(chain):
            nm = miss_addr.get(addr) or name_of(addr, sym) or '?'
            tag = 'MISSING' if addr in miss_addr else 'present'
            print('  %2d  0x%08X  %-28s %s' % (depth, addr, nm, tag))
        return 0
    return 0


def name_of(addr, sym):
    for n, (a, _) in sym.items():
        if a == addr:
            return n
    return None


if __name__ == '__main__':
    sys.exit(main())
