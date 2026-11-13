"""AP-EZ: build the platform layer, run its smoke test, and re-measure the Phase 1 link.

Phase 1's link is short exactly `N` undefined symbols (AP-EY measured 228 distinct). The platform
layer supplies the ones that are the PORT'S job rather than a missing decompiled unit, and this tool
is the measurement, in the same discipline AP-EX/AP-EY used for the endianness retrofit:

  1. COMPILE every `port/platform/*.c` with the same flags the transformed tree uses
     (`port_build.py`), so the layer cannot be "clean" under a different contract;
  2. RUN `port/platform/platform_test.c`, which maps MEM1 at its guest address - the layer's
     part-4 model requires it - and checks the behaviours the model claims, including the two the
     layer must NOT have (an alarm that fires, an `rfi`);
  3. LINK the 990 transformed objects + the platform objects + the generated data script, and print
     the identity `census = resolved + still-missing`, with the resolved set split by PROVENANCE
     (this is AP-EZ's correction: 193 of the 225 CALLED symbols have their PowerPC body on disk,
     removed as `asm` from a COMPILED unit, so they are transliterations and not decompilation).

Usage:
    python tools/port_platform.py                # compile + test + link + identity
    python tools/port_platform.py --compile-only
    python tools/port_platform.py --no-test
"""
import argparse
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import port_symusage    # AP-EZ: ONE definition of CALLED vs referenced (a prototype is not a call)

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CC = os.path.join(ROOT, 'tools', 'w64devkit', 'bin', 'gcc.exe')
PLATFORM_SRC = os.path.join(ROOT, 'port', 'platform')
PLATFORM_OBJ = os.path.join(ROOT, 'build', 'platform')
CODE_SRC = os.path.join(ROOT, 'port', 'code')
CODE_OBJ = os.path.join(ROOT, 'build', 'code')
TREE_OBJ = os.path.join(ROOT, 'build', 'port_be')
DEFSYM_RSP = os.path.join(ROOT, 'build', 'defsym_args.rsp')
IMAGE_RSP = os.path.join(ROOT, 'build', 'image_defsym.rsp')
UNDEF = os.path.join(ROOT, 'build', 'link_undefined_platform.txt')
EXE = os.path.join(ROOT, 'build', 'link_probe_platform.exe')
TEST_EXE = os.path.join(ROOT, 'build', 'platform_test.exe')

CFLAGS = ['-std=gnu11', '-O1', '-fno-strict-aliasing',
          '-ffp-contract=off',        # AP-FA: the FP model states every rounding explicitly
          '-I', os.path.join(ROOT, 'include'),
          '-I', os.path.join(ROOT, 'port', 'include'),
          '-I', PLATFORM_SRC,
          '-I', CODE_SRC,
          '-include', os.path.join(ROOT, 'port', 'include', 'tls_port_types.h'),
          '-include', os.path.join(ROOT, 'port', 'include', 'tls_be.h'),
          # AP-FA, decision (c): the ONE canonical guest prototype table. It is force-included
          # into the PORT's units only - the tree's own `extern void f(void);` declarations are
          # inert (they never call) and rewriting 230 of them to satisfy a force-include would be
          # churn in order to say nothing; `tools/port_code_proto.py` checks the tree instead.
          '-include', os.path.join(ROOT, 'port', 'include', 'tls_guest_api.h'),
          '-Wno-unknown-pragmas', '-Wno-implicit-function-declaration',
          '-Wno-int-conversion', '-Wno-incompatible-pointer-types', '-w']


def run(cmd, **kw):
    return subprocess.run(cmd, capture_output=True, text=True, errors='replace', **kw)


TEST_SRCS = ['platform_test.c', 'boot_test.c']
TEST_SUPPORT = ['test_guest_stubs.c']
CODE_TEST_SRCS = ['code_test.c']


def layer_sources():
    """The layer's own units. `platform_test.c` is deliberately NOT one of them: it defines six
    one-line stand-ins for the guest thread/time layer (src/OSThread.c, src/OSTime.c) so the test
    can run without the 990 objects, and those names would collide when the layer is linked
    against the tree."""
    return sorted(f for f in os.listdir(PLATFORM_SRC)
                  if f.endswith('.c') and f not in TEST_SRCS and f not in TEST_SUPPORT)


def code_sources():
    """AP-FA: the code layer's transliterations. `oracle_ref.c` and `code_probe.c` are the
    verification harnesses (`tools/port_code_check.py`), and `code_test.c` is the tracked test -
    none of them is part of the layer that links against the tree."""
    skip = {'oracle_ref.c', 'code_probe.c', 'code_test.c'}
    return sorted(f for f in os.listdir(CODE_SRC)
                  if f.endswith('.c') and f not in skip)


def compile_units(src_dir, obj_dir, files, label):
    os.makedirs(obj_dir, exist_ok=True)
    ok, bad = [], []
    for fn in files:
        obj = os.path.join(obj_dir, fn[:-2] + '.o')
        p = run([CC] + CFLAGS + ['-c', os.path.join(src_dir, fn), '-o', obj])
        if p.returncode == 0:
            ok.append((fn, obj))
        else:
            bad.append((fn, (p.stderr or '').strip().split('\n')[:6]))
    print('%s: %d/%d unit(s) compile' % (label, len(ok), len(ok) + len(bad)))
    for fn, err in bad:
        print('  FAIL %s' % fn)
        for line in err:
            print('       %s' % line)
    return ok if not bad else None


def compile_layer():
    return compile_units(PLATFORM_SRC, PLATFORM_OBJ, layer_sources(), 'platform layer')


def compile_code():
    return compile_units(CODE_SRC, CODE_OBJ, code_sources(), 'code layer')


def build_and_run_one_test(name, objs, defsyms, src_dir=PLATFORM_SRC, obj_dir=PLATFORM_OBJ,
                           extra_objs=()):
    src = os.path.join(src_dir, name)
    if not os.path.exists(src):
        print('no %s - that half of the layer is unverified' % os.path.join(
            os.path.basename(src_dir), name))
        return False
    test_obj = os.path.join(obj_dir, name[:-2] + '.o')
    support_objs = []
    for s in TEST_SUPPORT:
        so = os.path.join(PLATFORM_OBJ, s[:-2] + '.o')
        ps = run([CC] + CFLAGS + ['-c', os.path.join(PLATFORM_SRC, s), '-o', so])
        if ps.returncode != 0:
            print('%s: COMPILE FAIL' % s)
            print('\n'.join((ps.stderr or '').strip().split('\n')[:20]))
            return False
        support_objs.append(so)
    p = run([CC] + CFLAGS + ['-c', src, '-o', test_obj])
    if p.returncode != 0:
        print('%s: COMPILE FAIL' % name)
        print('\n'.join((p.stderr or '').strip().split('\n')[:20]))
        return False
    exe = os.path.join(ROOT, 'build', name[:-2] + '.exe')
    plat = [o for _, o in objs] + support_objs + list(extra_objs) + [test_obj]
    p = run([CC] + CFLAGS + plat + ['-o', exe] + defsyms)
    if p.returncode != 0:
        print('%s: LINK FAIL' % name)
        print('\n'.join((p.stderr or '').strip().split('\n')[:20]))
        return False
    t = run([exe], cwd=ROOT)
    out = (t.stdout or '') + (t.stderr or '')
    print(out.rstrip())
    return t.returncode == 0


def build_and_run_test(objs, code_objs=()):
    # AP-FA: the code layer's transliterations read three .sdata2 constants through their symbols;
    # the test build has no data script, so they are placed explicitly here (their ADDRESSES are
    # what the image says; the VALUES come from orig/main.dol, which code_test.c loads).
    syms = ['-Wl,--defsym,__OSErrorTable=0x807CB2B0',
            '-Wl,--defsym,WaitingQueue_807D1030=0x807D1030',
            '-Wl,--defsym,__OSFpscrEnableBits=0x8087E770',
            '-Wl,--defsym,lbl_80888550=0x80888550',
            '-Wl,--defsym,lbl_80888578=0x80888578',
            '-Wl,--defsym,lbl_8088857C=0x8088857C',
            # AP-FB (BATCH 1): the seven data symbols the integer/pointer class reads or takes the
            # address of. `lbl_<ADDR>` names, so the address is the name; the link's
            # `NEWLY undefined` line is what reports them, and `tools/port_defsym.py` places them.
            '-Wl,--defsym,lbl_80880C98=0x80880C98',
            '-Wl,--defsym,lbl_80880C9C=0x80880C9C',
            '-Wl,--defsym,lbl_808883DC=0x808883DC',
            '-Wl,--defsym,lbl_807CA2D8=0x807CA2D8',
            '-Wl,--defsym,lbl_807C9AA0=0x807C9AA0',
            '-Wl,--defsym,lbl_807C2710=0x807C2710',
            '-Wl,--defsym,lbl_8078FD70=0x8078FD70',
            # AP-FD (BATCH 2): the field-context vtable `field_initContext` takes the address of.
            '-Wl,--defsym,lbl_807785D8=0x807785D8',
            '-Wl,--defsym,lbl_807348A0=0x807348A0',
            '-Wl,--defsym,lbl_8087F518=0x8087F518',
            # AP-FG (BATCH 5): the twelve data symbols the destructor's closure reads.
            '-Wl,--defsym,lbl_8087EF08=0x8087EF08',
            '-Wl,--defsym,lbl_807C709C=0x807C709C',
            '-Wl,--defsym,lbl_807C7090=0x807C7090',
            '-Wl,--defsym,lbl_80778598=0x80778598',
            '-Wl,--defsym,lbl_80732048=0x80732048',
            '-Wl,--defsym,lbl_80778560=0x80778560',
            '-Wl,--defsym,lbl_80732088=0x80732088',
            '-Wl,--defsym,lbl_807320F4=0x807320F4',
            '-Wl,--defsym,lbl_80778550=0x80778550',
            '-Wl,--defsym,lbl_80778558=0x80778558',
            '-Wl,--defsym,lbl_807C80B0=0x807C80B0',
            '-Wl,--defsym,lbl_807C80C8=0x807C80C8',
            # AP-FL: PSMTXConcat's {0.0, 1.0} pair. THIS LIST IS ONE OF THREE COPIES -
            # `port/defsym_extra.txt` is the tracked authority, `port_code_check.py` has the
            # harness's - and the CODE TEST's link is the one that fails without it, which is the
            # only reason the copies stay honest. A hole fixed in one copy is still a hole in the
            # others (AP-EY's lesson (fff)).
            '-Wl,--defsym,lbl_8087E7B8=0x8087E7B8',
            # AP-FQ: the five .sdata2 floats `atn_Lockon_updateTargetTextures` initialises a fresh
            # lockon record with {1.0, 1.0, 0.0, 0.0, 0.0}. FIVE new symbols - the first batch since
            # AP-FG to introduce that many - and the fixed point must move by exactly that much.
            '-Wl,--defsym,lbl_80880B88=0x80880B88',
            '-Wl,--defsym,lbl_80880B8C=0x80880B8C',
            '-Wl,--defsym,lbl_80880B90=0x80880B90',
            '-Wl,--defsym,lbl_80880B94=0x80880B94',
            '-Wl,--defsym,lbl_80880B98=0x80880B98',
            # AP-GE (BATCH 29): THE ENTRY CHAIN's one data symbol - the DOL's own `.ctors` table
            # (data2, 0x8072D2A0..0x8072D440), which `__init_cpp` computes from a `lis`/`addi` pair.
            # THE FOURTH COPY of the data layer's list (`port/defsym_extra.txt` is the tracked
            # authority, `port_code_check.py` has the probe's, this one is the CODE TEST's), and it is
            # added in the same batch that adds the reader - the whole reason the copies stay honest.
            '-Wl,--defsym,_ctors=0x8072D2A0',
            # AP-GG (BATCH 31): `atn_HUD_projectWorldPoints`'s TWO POINTER WORDS - the FIFTH copy of
            # the data layer's list, and the one the CODE TEST links against. `lbl_8087EFB4` was
            # already undefined in this link before the batch (the tree's compiled units read it);
            # `lbl_8087EF40` is new BECAUSE `port/code/hud.c` reads it, which is exactly the
            # `NEWLY undefined` mechanism: the batch that adds a reader is the one that has to place
            # what it reads, and `port/defsym_extra.txt` is the tracked authority for it.
            '-Wl,--defsym,lbl_8087EFB4=0x8087EFB4',
            '-Wl,--defsym,lbl_8087EF40=0x8087EF40',
            # AP-GI (BATCH 33): `main`'s NINETEEN DATA ADDRESSES - the SIXTH copy of the data layer's
            # list, and the one the CODE TEST links against. Fourteen are the `.sda21` pointer words
            # `port_body_price.py` priced, one is the BYTE flag at 0x8087F538, one is the `lis`-based
            # two-word vtable at 0x807C8A98, and four are the `lis`/`addi` object/string addresses
            # (0x80775B30/B60/B98/BC8) that the `.sda21` scan cannot see. All nineteen are NEW
            # undefined names the first time `port/code/main.c` is linked - which is trap (PPPP) and
            # AP-GH's own `164 -> 185` prediction, measured one link later.
            '-Wl,--defsym,lbl_8087EE90=0x8087EE90',
            '-Wl,--defsym,lbl_8087EE94=0x8087EE94',
            '-Wl,--defsym,lbl_8087EE98=0x8087EE98',
            '-Wl,--defsym,lbl_8087EEB8=0x8087EEB8',
            '-Wl,--defsym,lbl_8087EEE0=0x8087EEE0',
            '-Wl,--defsym,lbl_8087EF70=0x8087EF70',
            '-Wl,--defsym,lbl_8087EFE8=0x8087EFE8',
            '-Wl,--defsym,lbl_8087F0A8=0x8087F0A8',
            '-Wl,--defsym,lbl_8087F4E8=0x8087F4E8',
            '-Wl,--defsym,lbl_8087F530=0x8087F530',
            '-Wl,--defsym,lbl_8087F534=0x8087F534',
            '-Wl,--defsym,lbl_8087F538=0x8087F538',
            '-Wl,--defsym,lbl_8087F540=0x8087F540',
            '-Wl,--defsym,lbl_8087F9A0=0x8087F9A0',
            '-Wl,--defsym,lbl_807C8A98=0x807C8A98',
            '-Wl,--defsym,lbl_80775B30=0x80775B30',
            '-Wl,--defsym,lbl_80775B60=0x80775B60',
            '-Wl,--defsym,lbl_80775B98=0x80775B98',
            '-Wl,--defsym,lbl_80775BC8=0x80775BC8',
            # AP-GM (BATCH 37): `runtime_clampDouble`'s 24-byte table of THREE DOUBLES {0.0, 2^32,
            # 2^31} at 0x807667C0 - the SEVENTH copy of the data layer's list, and the one the CODE
            # TEST links against. It is a `lis`/`addi` address (`port_body_price.py` reports "0 data
            # references" for the body it belongs to), so the `.sda21` scan cannot see it and the
            # tracked authority is `port/defsym_extra.txt`. `test_clamp_double` reads all three words
            # back through this symbol and asserts their bit patterns, so a wrong placement fails the
            # tracked test before it can reach a case.
            '-Wl,--defsym,lbl_807667C0=0x807667C0',
            # AP-GN (BATCH 38): the GX driver's state-block POINTER, `.sda21` form (`lwz r4, 376(r2)` =
            # 0x80888718). THE EIGHTH copy of the data layer's list, and the one the CODE TEST links
            # against; the symbol is already placed by the 990 tree (AP-EX), so this line moves no
            # census - it is what lets `port/code/gx_framebuf.c` and `test_gx_gamma` name it.
            '-Wl,--defsym,__GXData=0x80888718',
            # AP-GP (BATCH 40): `fn_80607120`'s TWO `.sda21` words - the first DATA MOVE a code-layer
            # batch has made since AP-GM, and the EIGHTH copy of the data layer's list (this one is
            # the CODE TEST's link). `lbl_8087FE98` has been in the layer since AP-EX (the transformed
            # tree's own units read it) and is only NAMED here; `lbl_8087FEA4` is NEW and is the one
            # the census counts: its only two readers are removed `asm` blocks, so it appears in
            # NEITHER link's undefined list and `port/defsym_extra.txt` is the only authority that can
            # hold it. `test_vi_pending_bits` reads both words back through these symbols.
            '-Wl,--defsym,lbl_8087FEA4=0x8087FEA4',
            '-Wl,--defsym,lbl_8087FE98=0x8087FE98',
            # AP-GO (BATCH 39): the `.sda21` DEFAULT `fn_800BDB40` falls back to when its argument is
            # 0 (`lwz r0, -26376(r13)` = 0x8087EFB8). Already placed by the 990 tree, so no census
            # moves; this is the NINTH copy of the data layer's list, for the code test.
            '-Wl,--defsym,lbl_8087EFB8=0x8087EFB8']
    ok = True
    for name in TEST_SRCS:
        ok = build_and_run_one_test(name, objs, syms) and ok
        print('')
    code_list = [o for _, o in code_objs]
    for name in CODE_TEST_SRCS:
        ok = build_and_run_one_test(name, objs, syms, CODE_SRC, CODE_OBJ, code_list) and ok
        print('')
    return ok


def link_identity(objs, code_objs=()):
    if not os.path.exists(DEFSYM_RSP):
        print('missing %s - run tools/port_defsym.py first' % DEFSYM_RSP)
        return 2
    tree = [os.path.join(TREE_OBJ, f) for f in sorted(os.listdir(TREE_OBJ)) if f.endswith('.o')]
    if not tree:
        print('missing objects in %s - run tools/port_build.py --be first' % TREE_OBJ)
        return 2
    plat = [o for _, o in objs] + [o for _, o in code_objs]
    rsp = os.path.join(ROOT, 'build', 'platform_link_objs.rsp')
    with open(rsp, 'w', encoding='utf-8', newline='\n') as f:
        for o in tree + plat:
            f.write('"%s"\n' % o)
    # AP-EZ (2): `image_defsym.rsp` carries the two symbols the data layer used to refuse -
    # `_stack_addr`/`_stack_end` - DERIVED from `orig/main.dol`'s bss end by `tools/port_image.py`,
    # together with `_db_stack_addr` and the linker script's `__ArenaLo`/`__ArenaHi`.
    extra = ['@' + IMAGE_RSP] if os.path.exists(IMAGE_RSP) else []
    p = run([CC, '-o', EXE, '@' + rsp, '@' + DEFSYM_RSP] + extra + ['-Wl,--noinhibit-exec'])
    text = (p.stderr or '') + (p.stdout or '')
    refs = []
    for m in re.finditer(r"undefined reference to [`'\"]([^`'\"\s]+)", text):
        refs.append(m.group(1))
    with open(UNDEF, 'w', encoding='utf-8', newline='\n') as f:
        for n in sorted(set(refs)):
            f.write(n + '\n')
    if not refs:
        print('LINK CLEAN - 0 undefined references')
        return 0
    distinct = sorted(set(refs))
    # classify by provenance: is the symbol's PowerPC body on disk in a COMPILED unit?
    inv = {}
    inv_path = os.path.join(ROOT, 'port', 'generated', 'asm_inventory.tsv')
    if os.path.exists(inv_path):
        for line in open(inv_path, encoding='utf-8'):
            p2 = line.split('\t')
            if len(p2) >= 6 and p2[1] != 'name':
                inv.setdefault(p2[1], []).append(p2[0])
    excluded = set()
    ex_path = os.path.join(ROOT, 'port', 'exclude.txt')
    if os.path.exists(ex_path):
        for line in open(ex_path, encoding='utf-8'):
            line = line.split('#', 1)[0].strip()
            if line:
                excluded.add(line)
    tree_text = '\n'.join(open(os.path.join(ROOT, 'port', 'generated', 'c_only_be', f),
                               encoding='utf-8', errors='replace').read()
                          for f in sorted(os.listdir(os.path.join(ROOT, 'port', 'generated', 'c_only_be')))
                          if f.endswith('.c'))
    usage = port_symusage.Usage(tree_text)
    # AP-GI: THE SAME `bl` RULE `port_defsym.py` NOW USES, AND FOR THE SAME MEASURED REASON.
    # `port_split` removes every `asm` body from the transformed tree and leaves one comment per
    # body, so a body called only from another `asm` block is PRESENT as a comment and ABSENT as a
    # call - MEASURED on `main`'s 20 callees: this split classified all twenty as REFERENCE-ONLY
    # (DATA) before the retail text was added as the second input. The retail text has the `bl`.
    usage.set_asm_text('\n'.join(open(os.path.join(ROOT, 'src', f), encoding='utf-8', errors='replace').read()
                                 for f in sorted(os.listdir(os.path.join(ROOT, 'src')))
                                 if f.endswith('.c')))
    called_set, referenced_set, absent_set = usage.classify(distinct)
    called_set = set(called_set)
    data = [n for n in distinct if n not in called_set and n in set(referenced_set)]
    absent = [n for n in distinct if n in set(absent_set)]
    code_a, code_b, code_c, code_d = [], [], [], []
    for n in distinct:
        if n not in called_set:
            continue
        # AP-GA: the inventory (`port/generated/asm_inventory.tsv`) and `src/` carry the DECOMP's name
        # (`PlayRecordCallback`), the link carries the MANGLED one (`PlayRecordCallback_805F7050`), so
        # an exact-name lookup puts a body with 1 204 instructions of asm on disk into bucket D ("NO
        # body anywhere"). The base name is consulted ONLY when the inventory itself carries it - a
        # blind suffix strip would turn `fn_800D6898` into `fn`.
        base = port_symusage.base_name(n)
        body = inv.get(n)
        if body is None and base != n and base in inv:
            body = inv[base]
        look = base if (base != n and base in inv) else n
        if body and body[0] not in excluded:
            code_a.append(n)                       # transliteration available in src/
        elif body:
            code_c.append(n)                       # asm body in an EXCLUDED unit
        else:
            src_hit = None
            sd = os.path.join(ROOT, 'src')
            for f in sorted(os.listdir(sd)):
                if not f.endswith('.c'):
                    continue
                t = open(os.path.join(sd, f), encoding='utf-8', errors='replace').read()
                if re.search(r'^[A-Za-z_][\w \*]*?\b' + re.escape(look) + r'\s*\([^;{]*\)\s*\{', t, re.M):
                    src_hit = f
                    break
            if src_hit and src_hit in excluded:
                code_b.append(n)                   # C body in an EXCLUDED unit
            elif src_hit:
                code_a.append(n)
            else:
                code_d.append(n)                   # no body anywhere
    print('link: %d undefined reference occurrence(s), %d distinct' % (len(refs), len(distinct)))
    print('  CALLED (needs CODE): %d' % (len(code_a) + len(code_b) + len(code_c) + len(code_d)))
    print('    A: asm body in src/ from a COMPILED unit (transliteration) : %d' % len(code_a))
    print('    B: C body in an EXCLUDED unit (transcription)               : %d' % len(code_b))
    print('    C: asm body in an EXCLUDED unit (transcription)             : %d' % len(code_c))
    print('    D: NO body anywhere (SDK contract / intrinsic / shim)       : %d' % len(code_d))
    print('  REFERENCE-ONLY (DATA): %d' % len(data))
    print('  absent entirely      : %d' % len(absent))
    with open(os.path.join(ROOT, 'build', 'link_platform_split.tsv'), 'w',
              encoding='utf-8', newline='\n') as f:
        f.write('symbol\tclass\n')
        for n in sorted(distinct):
            cls = ('A' if n in code_a else 'B' if n in code_b else 'C' if n in code_c
                   else 'D' if n in code_d else 'DATA')
            f.write('%s\t%s\n' % (n, cls))
    print('  -> %s' % UNDEF)
    print('  -> %s' % os.path.join(ROOT, 'build', 'link_platform_split.tsv'))
    return 0


def baseline_identity(baseline):
    """The identity the session is judged on: `baseline = resolved + still-missing`, with the resolved
    set listed and any NEWLY undefined symbol named. A resolved symbol that is not from the baseline,
    or a symbol that vanished from the census without being defined, is the kind of silent movement
    this project's identities exist to catch."""
    if not os.path.exists(baseline):
        print('no baseline list at %s' % baseline)
        return
    old = [l.strip() for l in open(baseline, encoding='utf-8').read().splitlines() if l.strip()]
    new_path = UNDEF
    if not os.path.exists(new_path):
        print('no post-platform list; run the link first')
        return
    new = [l.strip() for l in open(new_path, encoding='utf-8').read().splitlines() if l.strip()]
    os_, ns = set(old), set(new)
    resolved = sorted(os_ - ns)
    added = sorted(ns - os_)
    print('baseline %d = RESOLVED %d + still-missing %d%s'
          % (len(old), len(resolved), len(os_ & ns),
             '' if len(resolved) + len(os_ & ns) == len(old) else '   *** DOES NOT ADD UP ***'))
    print('  resolved (%d): %s' % (len(resolved), ', '.join(resolved)))
    if added:
        print('  NEWLY undefined (%d) - the layer introduced these: %s' % (len(added), ', '.join(added)))
    else:
        print('  NEWLY undefined: 0')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--compile-only', action='store_true')
    ap.add_argument('--no-test', action='store_true')
    ap.add_argument('--no-link', action='store_true')
    ap.add_argument('--baseline', default=os.path.join(ROOT, 'port', 'link_baseline_ga.txt'),
                    help='the link\'s undefined list BEFORE the platform layer - 229 names. AP-GA '
                         're-derived it AND made it TRACKED: the 228-name baseline lived in '
                         '`build/link_undefined4.txt`, which is gitignored, so a fresh clone had no '
                         'identity to check (trap (JJ): a fixed point in a gitignored artifact has a '
                         'size, not an identity). The 228 was captured while the DATA layer still '
                         'placed the FUNCTION `PlayRecordCallback_805F7050` at its guest address, so '
                         'that symbol never reached an undefined list; the alias-aware classifier '
                         'moved it to the CODE layer, so the true pre-platform set is '
                         '229 = 164 real bodies + `WinMain` (a CRT startup artifact of this probe: '
                         'with no `main`, ld falls back to `WinMainCRTStartup`) + 64 resolved.')
    a = ap.parse_args()
    if not os.path.exists(CC):
        print('compiler not found: %s' % CC)
        return 2
    objs = compile_layer()
    if objs is None:
        return 2
    code_objs = compile_code()
    if code_objs is None:
        return 2
    if a.compile_only:
        return 0
    ok_test = True
    if not a.no_test:
        print('')
        ok_test = build_and_run_test(objs, code_objs)
    if not a.no_link:
        print('')
        link_identity(objs, code_objs)
        print('')
        baseline_identity(a.baseline)
    return 0 if ok_test else 1


if __name__ == '__main__':
    sys.exit(main())
