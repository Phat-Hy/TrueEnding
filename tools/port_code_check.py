"""AP-FA: the numeric proof for the code layer - the transliterations vs the RUNNER's own model.

Two programs are built from one shared case generator (`port/code/code_cases.h`):

  * `port/code/oracle_ref.c` - the same five functions written against
    `tools/DolRecomp/src/cpu/cpu.h`'s instruction models (`ppc_ps_*`, `ppc_f*`, `ppc_psq_*`), i.e.
    the model the accepted 2 259-row timeline was measured on. It links `cpu.c` itself.
  * `port/code/code_probe.c` - the PORT's transliterations (`port/code/vec.c`, `mtx.c`), on real
    guest memory mapped at 0x80000000, reading the .sdata2 constants out of `orig/main.dol`.

Both write the same big-endian operands at the same guest addresses and print the same line per
case, so a differing line is a MODEL difference. 2 048 cases cover all five functions, the special
values (zero, -0, denormals, infinities, qNaN/sNaN) and ordinary magnitudes.

It also cross-checks the ONE decision that cannot be a fixture: (a) `frsqrte` is the project's
32-entry estimate model, not `1/sqrt`. The tool reports how many of the sampled inputs the two
would disagree on, so "the reuse matters" is a number rather than an assertion.

Usage:
    python tools/port_code_check.py                 # build + compare + frsqrte sensitivity
    python tools/port_code_check.py --cases 8192    # more inputs
"""
import argparse
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CC = os.path.join(ROOT, 'tools', 'w64devkit', 'bin', 'gcc.exe')
OUT = os.path.join(ROOT, 'build', 'code_check')
CPU_SRC = os.path.join(ROOT, 'tools', 'DolRecomp', 'src', 'cpu', 'cpu.c')
CPU_INC = os.path.join(ROOT, 'tools', 'DolRecomp', 'src')
CODE = os.path.join(ROOT, 'port', 'code')
PLATFORM = os.path.join(ROOT, 'port', 'platform')
INCLUDE = os.path.join(ROOT, 'port', 'include')

PORT_CFLAGS = ['-std=gnu11', '-O1', '-fno-strict-aliasing', '-ffp-contract=off',
               '-I', os.path.join(ROOT, 'include'),
               '-I', INCLUDE,
               '-I', PLATFORM,
               '-I', CODE,
               '-include', os.path.join(INCLUDE, 'tls_port_types.h'),
               '-include', os.path.join(INCLUDE, 'tls_be.h'),
               '-include', os.path.join(INCLUDE, 'tls_guest_api.h'),
               '-Wno-unknown-pragmas', '-Wno-implicit-function-declaration',
               '-Wno-int-conversion', '-Wno-incompatible-pointer-types', '-w']

DEFSYMS = ['-Wl,--defsym,__OSErrorTable=0x807CB2B0',
           '-Wl,--defsym,WaitingQueue_807D1030=0x807D1030',
           '-Wl,--defsym,__OSFpscrEnableBits=0x8087E770',
           '-Wl,--defsym,lbl_80888550=0x80888550',
           '-Wl,--defsym,lbl_80888578=0x80888578',
           '-Wl,--defsym,lbl_8088857C=0x8088857C',
           # AP-FB (BATCH 1): the seven data symbols the integer/pointer class reads or takes the
           # address of. They are `lbl_<ADDR>` names, so the address IS the name and the data layer
           # places them with no derivation - these are the same values here, and the probe's
           # agreement with the oracle is what checks that the tree's labels agree with the image.
           '-Wl,--defsym,lbl_80880C98=0x80880C98',
           '-Wl,--defsym,lbl_80880C9C=0x80880C9C',
           '-Wl,--defsym,lbl_808883DC=0x808883DC',
           '-Wl,--defsym,lbl_807CA2D8=0x807CA2D8',
           '-Wl,--defsym,lbl_807C9AA0=0x807C9AA0',
           '-Wl,--defsym,lbl_807C2710=0x807C2710',
           '-Wl,--defsym,lbl_8078FD70=0x8078FD70',
           # AP-FD (BATCH 2): the one data symbol the two new bodies read - the field-context
           # vtable whose ADDRESS `field_initContext` stores at self+0x0.
           '-Wl,--defsym,lbl_807785D8=0x807785D8',
           '-Wl,--defsym,lbl_807348A0=0x807348A0',
           '-Wl,--defsym,lbl_8087F518=0x8087F518',
           # AP-FG (BATCH 5): the TWELVE data symbols the destructor's closure reads or takes the
           # address of. All `lbl_<ADDR>` names, so the address IS the name and the data layer
           # places them with no derivation; the first link after these bodies land must print them.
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
           # AP-FL: PSMTXConcat's {0.0, 1.0} pair. This list is the HARNESS's copy of the data
           # layer - it has to be kept in step with `port/defsym_extra.txt` by hand, and the LINK is
           # what proves the two agree (a symbol in one and not the other is an undefined reference
           # here, or a `NEWLY undefined` line in `port_platform.py`).
           '-Wl,--defsym,lbl_8087E7B8=0x8087E7B8',
           # AP-FQ: the five .sdata2 floats `atn_Lockon_updateTargetTextures` initialises every
           # fresh lockon record with {1.0, 1.0, 0.0, 0.0, 0.0} (`lfs f27..f31, -31256..-31240(r2)`).
           '-Wl,--defsym,lbl_80880B88=0x80880B88',
           '-Wl,--defsym,lbl_80880B8C=0x80880B8C',
           '-Wl,--defsym,lbl_80880B90=0x80880B90',
           '-Wl,--defsym,lbl_80880B94=0x80880B94',
           '-Wl,--defsym,lbl_80880B98=0x80880B98',
           # AP-GE (BATCH 29): THE ENTRY CHAIN's ONE data symbol, and the first one the code layer
           # has placed since AP-GA removed `PlayRecordCallback_805F7050` from the data layer. It is
           # NOT a `lbl_<ADDR>` name: the retail table has a real name (`_ctors`, symbols.map line
           # 18413, 0x8072D2A0, size 0) because it is a LINKER-SCRIPT symbol spanning the DOL's
           # data2 section (0x8072D2A0..0x8072D440, 416 B at file offset 0x7293A0). `__init_cpp`
           # computes this address from a `lis`/`addi` pair, so the body cannot run without it -
           # and it is the reason 101 static constructors are reachable at all: they live in this
           # table and in NO name-based list (see `build/ctors_probe.py`).
           '-Wl,--defsym,_ctors=0x8072D2A0',
           # AP-GG (BATCH 31): `atn_HUD_projectWorldPoints`'s TWO POINTER WORDS. Both are `lbl_<ADDR>`
           # names in the image's `.bss` (0x807C66C0..0x808893B0), so the address IS the name; the body
           # loads a POINTER out of each (`lwz r3, -26380(r13)` / `lwz r0, -26496(r13)`), and the case
           # plants both values at these addresses - so the probe, the oracle and the TRACKED TEST all
           # read the same two words, and the real port reaches them through `&lbl_...`, which is what
           # makes a wrong defsym placement a differing line rather than a silent split.
           '-Wl,--defsym,lbl_8087EFB4=0x8087EFB4',
           '-Wl,--defsym,lbl_8087EF40=0x8087EF40',
           # AP-GI (BATCH 33): `main`'s NINETEEN DATA ADDRESSES. Fourteen are the `.sda21` pointer
           # words AP-GH's `port_body_price.py` priced (0x8087EE90 .. 0x8087F9A0), one is the BYTE
           # flag at 0x8087F538, `lbl_807C8A98` is a `lis`-based two-word vtable, and the four
           # `lbl_80775B*` are `lis`/`addi` object/string addresses the `.sda21` scan cannot see -
           # so the body's data REFERENCES are 37 sites / 19 distinct addresses, and the price
           # table's "14 unplaced" counts only the form it scans. Each is `lbl_<ADDR>`, so the
           # address IS the name; the case plants the values at these addresses and the tracked
           # test restores them (trap (RRRR)).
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
           # AP-GM (BATCH 37): `runtime_clampDouble`'s ONE data address, and the first one whose price
           # tool reading is WRONG rather than incomplete: `port_body_price.py` reports "0 data
           # references" for this body, because the retail computes the address with `lis r4,-32650` +
           # `addi r4,r4,26560` = 0x807667C0, which is neither `.sda21` nor a name the 990 tree
           # references. It is a 24-byte table of THREE DOUBLES {0.0, 2^32, 2^31} in the image's data4
           # section, and those three words ARE the function's semantics (the clamp is 2^32, the
           # unsigned offset is 2^31 - in the reverse of their natural order). The probe reads the
           # IMAGE's own bytes through this symbol, the oracle plants the same bits from its own
           # measured copy, and `build/a12_third.py` re-derives them from orig/main.dol a third time.
           '-Wl,--defsym,lbl_807667C0=0x807667C0',
           # AP-GN (BATCH 38): the GX driver's state-block POINTER - the `.sda21` form (`lwz r4, 376(r2)`,
           # i.e. 0x80888718). It has been placed by the 990-tree data layer since AP-EX
           # (`build/symbols.map` has it BY NAME, size 4), so this is NOT a data move and the census
           # does not change: it is the CODE layer naming a symbol it now reads, exactly as AP-GE did
           # for `_ctors` and AP-GI for the four `lbl_80775B*`. The case plants a pointer to its OWN
           # object at this address, so `fn_80615400`'s `stw` lands in case memory.
           '-Wl,--defsym,__GXData=0x80888718',
           # AP-GO (BATCH 39): the `.sda21` DEFAULT that `fn_800BDB40` falls back to when its
           # argument is 0. Already placed by the data layer; this line is the code layer NAMING it,
           # as for __GXData in AP-GN.
           '-Wl,--defsym,lbl_8087EFB8=0x8087EFB8',
           # AP-GP (BATCH 40): `fn_80607120`'s TWO `.sda21` words. The LATCH `lbl_8087FEA4` is this
           # batch's one data move (the census 641 -> 642); the PENDING-BIT word `lbl_8087FE98` has
           # been placed since AP-EX and is named here only because `port/code/vi.c` now reads it. The
           # case plants BOTH at these addresses - the latch through `tls_case_vm_latch`, the pending
           # word through `tls_case_vm_flag` - so a wrong placement is a differing case line and not a
           # silent split, and the three words BETWEEN and AFTER them are poisoned (the store-extent
           # proof: `m0=` at +4, `m1=` at +8, `nb=` at +0x10).
           '-Wl,--defsym,lbl_8087FEA4=0x8087FEA4',
           '-Wl,--defsym,lbl_8087FE98=0x8087FE98']


def run(cmd, **kw):
    return subprocess.run(cmd, capture_output=True, text=True, errors='replace', **kw)


def need(ok, what, p=None):
    if not ok:
        print('%s: FAILED' % what)
        if p is not None:
            print('\n'.join(((p.stderr or '') + (p.stdout or '')).strip().split('\n')[:24]))
        sys.exit(2)


def layer_sources():
    skip = {'platform_test.c', 'boot_test.c', 'code_test.c', 'test_guest_stubs.c',
            'oracle_ref.c', 'code_probe.c'}
    return [os.path.join(PLATFORM, f) for f in sorted(os.listdir(PLATFORM))
            if f.endswith('.c') and f not in skip]


def code_sources():
    skip = {'oracle_ref.c', 'code_probe.c', 'code_test.c'}
    return [os.path.join(CODE, f) for f in sorted(os.listdir(CODE))
            if f.endswith('.c') and f not in skip]


def build_oracle():
    os.makedirs(OUT, exist_ok=True)
    cpu_obj = os.path.join(OUT, 'cpu_ref.o')
    p = run([CC, '-O1', '-ffunction-sections', '-fdata-sections', '-I', CPU_INC, '-c', CPU_SRC,
             '-o', cpu_obj])
    need(p.returncode == 0, 'cpu.c (the reference model) compile', p)
    oracle_obj = os.path.join(OUT, 'oracle_ref.o')
    p = run([CC, '-O1', '-ffp-contract=off', '-I', CPU_INC, '-I',
             os.path.join(CPU_INC, 'cpu'), '-I', CODE, '-c',
             os.path.join(CODE, 'oracle_ref.c'), '-o', oracle_obj])
    need(p.returncode == 0, 'oracle_ref.c compile', p)
    exe = os.path.join(OUT, 'oracle.exe')
    p = run([CC, oracle_obj, cpu_obj, '-o', exe, '-Wl,--gc-sections', '-lm'])
    need(p.returncode == 0, 'oracle link', p)
    return exe


def build_probe():
    os.makedirs(OUT, exist_ok=True)
    objs = []
    for src in layer_sources() + code_sources() + [
            os.path.join(PLATFORM, 'test_guest_stubs.c'),
            os.path.join(CODE, 'code_probe.c')]:
        obj = os.path.join(OUT, os.path.basename(src)[:-2] + '.o')
        p = run([CC] + PORT_CFLAGS + ['-c', src, '-o', obj])
        need(p.returncode == 0, '%s compile' % os.path.basename(src), p)
        objs.append(obj)
    exe = os.path.join(OUT, 'probe.exe')
    p = run([CC] + PORT_CFLAGS + objs + ['-o', exe] + DEFSYMS + ['-lm'])
    need(p.returncode == 0, 'probe link', p)
    return exe


def rsqrt_sensitivity():
    """How many sampled inputs the reference estimate model and an exact 1/sqrt disagree on."""
    src = os.path.join(OUT, 'rsqrt_diff.c')
    os.makedirs(OUT, exist_ok=True)
    with open(src, 'w', encoding='utf-8', newline='\n') as f:
        f.write('''#include <stdio.h>
#include <string.h>
#include <math.h>
extern double ppc_approx_rsqrt(double);
unsigned int g_runner_current_frame = 0u;
int main(void) {
    unsigned int i, diff_refine = 0, diff_bits = 0;
    unsigned int x = 0x1F123BB5u;
    for (i = 0; i < 4096u; ++i) {
        unsigned int b;
        float f; double est, exact;
        x = x * 1664525u + 1013904223u;
        b = x;
        memcpy(&f, &b, 4);
        if (!(f > 0.0f) || !(f < 1e30f)) continue;
        est = ppc_approx_rsqrt((double)f);
        exact = 1.0 / sqrt((double)f);
        if (memcmp(&est, &exact, 8) != 0) diff_bits++;
        {
            float e1 = (float)(0.5 * est * (3.0 - (double)f * est * est));
            float e2 = (float)(0.5 * exact * (3.0 - (double)f * exact * exact));
            if (memcmp(&e1, &e2, 4) != 0) diff_refine++;
        }
    }
    printf("%u %u\\n", diff_bits, diff_refine);
    return 0;
}
''')
    obj = os.path.join(OUT, 'cpu_ref.o')
    exe = os.path.join(OUT, 'rsqrt_diff.exe')
    p = run([CC, '-O1', '-ffp-contract=off', src, obj, '-o', exe, '-Wl,--gc-sections', '-lm'])
    need(p.returncode == 0, 'rsqrt sensitivity build', p)
    r = run([exe])
    need(r.returncode == 0, 'rsqrt sensitivity run', r)
    return [int(x) for x in (r.stdout or '0 0').split()]


def fixture_table_lines(per_kind=3):
    """Build the C fixture table for `port/code/code_test.c` out of `oracle.out`.

    AP-FB's trap (a) is the reason this exists: A FIXTURE TABLE IS ONLY VALID FOR THE CASE
    GENERATOR THAT PRODUCED IT (extending `index % 5` to `index % 12` silently re-pointed all 28
    fixtures at other functions and 20 of them failed). Hand-editing expected words is the same
    mistake one step later, so the table is EMITTED from the oracle's own output.

    AP-FL: the lines are RETURNED rather than printed, so `--write-fixtures` can apply them in
    place. Pasting the block by hand is the step that produced AP-FF's trap (d) - a script that
    re-inserts is not idempotent - and a paste is a script with a human in it.

    Kinds whose line is not a word list are skipped: `TLS_CASE_TOWN` prints a CALL LOG
    (`n=... lost=... f/r3/r4 ...`), not words, and its proof is the 2 048-case comparison plus
    `code_test.c`'s own dispatch test.
    """
    path = os.path.join(OUT, 'oracle.out')
    if not os.path.exists(path):
        print('no %s - run the comparison first (it writes it)' % path)
        return None
    seen = {}
    out = ['    /* EMITTED by `python tools/port_code_check.py --write-fixtures` from '
           'build/code_check/oracle.out.',
           '     * Do not hand-edit: re-emit after any change to the case generator. */']
    for line in open(path, encoding='utf-8'):
        f = line.split()
        if len(f) < 3:
            continue
        try:
            index = int(f[0])
            kind = int(f[1])
            int(f[2], 16)
        except ValueError:
            continue
        if kind in (12, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 31, 32, 33, 34, 35, 36, 37, 38,
                    40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 60, 61, 62, 63, 64, 65, 66, 67,
                    68, 69, 70, 71, 72, 73, 74):
            # 12 TLS_CASE_TOWN: a CALL LOG, not a word list;
            # 17 TLS_CASE_SHOCK_FREE: three words at UNRELATED addresses, which (base, count)
            #    cannot express;
            # 18-22 AP-FG's five closure kinds: their lines MIX named words and digests (`flag=`,
            #    `c3c=`, `chain=`, `dig=`, `n=`), so they are not a contiguous word list either.
            # 25 TLS_CASE_MEMGET (AP-FJ) and 26 TLS_CASE_LCENABLE (AP-FJ) are the same shape: named
            #    words, a digest and a call log. Their proof is the 2 048-case comparison plus
            #    `code_test.c`'s `test_mem_get_alloc_size()` / `test_locked_cache()`.
            #    AP-FF's trap (c) is why they are SKIPPED rather than recorded with whatever
            #    8-character tokens happen to appear - a fixture that claims to cover a kind it
            #    cannot describe is worse than no fixture.
            # 31 TLS_CASE_FOCUSMV (AP-FM) is a contiguous word list but it is THIRTY-SIX words long,
            #    and a fixture row holds sixteen (`fixture.bits[16]`, one of them the return) - the
            #    window cannot shrink either: it is three matrices because the body writes `count`
            #    of them and the unreached ones stay poisoned, which is what makes "one matrix too
            #    few/many" a differing word. Its bit-exact proof is `code_test.c`'s
            #    `test_focus_matrices()`, which computes the product from the operands by hand.
            # 32 TLS_CASE_ALLOC (AP-FN) is a CALL LOG like 12 - `n= lost= fn/r3/r4/r5/r6/r7 ...` - and
            #    its proof is the 2 048-case comparison plus `code_test.c`'s `test_allocator()`.
            # 34 TLS_CASE_MEMALLOC (AP-FP) is the same shape one level up - named words (`fl=`, `m=`,
            #    `g3c=`, `gcc=`), a digest, a chain node and an EIGHT-slot call log - and its proof is
            #    the 2 048-case comparison plus `code_test.c`'s `test_mem_alloc()`, which states the
            #    constructor-to-guard-to-walk interlock against the retail's own numbers.
            # 35 TLS_CASE_MEMTEX (AP-FQ) prints `cnt=`, three `e=` fields (an entry's [4]/[8]/[0x11]),
            #    three `r=` groups read THROUGH `entry[8]`, and a LOG DIGEST - `lg=` - because this
            #    kind's log reaches fourteen events and a partly printed log is a silent hole. Its
            #    proof is the 2 048-case comparison plus `code_test.c`'s `test_target_textures()`.
            # 36 TLS_CASE_BLEND2 and 37 TLS_CASE_BLEND3 (AP-FR) are contiguous word lists but THIRTY-SIX
            #    words long, the same shape and the same reason as 31: the region is three matrices
            #    because the body writes `count` of them and the unreached ones stay poisoned. Their
            #    bit-exact proof is `code_test.c`'s `test_matrix_blend()`, which computes the blend
            #    from the operands with small integers.
            # 38 TLS_CASE_DCZERO (AP-FR) prints six named words and a DIGEST over a 96-word block
            #    (`b0= b1= b2= b8= past= dig=`), so it is not a word list either. Its proof is the
            #    2 048-case comparison plus `code_test.c`'s `test_zero_range()`.
            # 40 TLS_CASE_RADARMV and 41 TLS_CASE_RADARB (AP-FS) are the same 36-word shape as 31 and
            #    36/37 - the radar loops write `count` (0..3) of three matrices and count 0 must leave
            #    all thirty-six poisoned. Their proof is `code_test.c`'s `test_radar_loops()`.
            # 42 TLS_CASE_DMAWAIT (AP-FS) prints the published MODEL state (`hid2= after= len= ql=`),
            #    not memory at all. Its proof is `code_test.c`'s `test_dma_wait()`, which states the
            #    terminating cells and DERIVES (without driving) the two that never return.
            # 44 TLS_CASE_ARBLEND3 (AP-FU) prints `pp=` - the CALLER'S POINTER WORD, which the body
            #    advances - and then the same thirty-six destination words, so it is not one
            #    contiguous region either, and a 37-word row would not fit `fixture.bits[16]`
            #    anyway. Its proof is `code_test.c`'s `test_radar_accumulate3()`, which computes the
            #    three-term blend AND the advanced pointer from the operands.
            # 45/46 TLS_CASE_LCDMAOUT / TLS_CASE_LCDMAIN (AP-FV) print the PUBLISHED MODEL STATE
            #    (`u=`, `l=`), not memory: the two DMA programmers write two SPRs and nothing else.
            #    Their proof is the 2 048-case comparison plus `code_test.c`'s `test_lc_dma()`, which
            #    states both words for both bodies from the operands by hand.
            # 49 TLS_CASE_ARBLEND4 (AP-FX) is 44's payload one term wider: `pp=` plus thirty-six
            #    words, i.e. the same 37-word shape that does not fit `fixture.bits[16]`. Its proof
            #    is `code_test.c`'s `test_compass_accumulate4()`, which computes the FOUR-term blend,
            #    the 0x24 record stride and the advanced pointer from the operands.
            # 50 TLS_CASE_MODELMTX (AP-FY) is THE ROOT's kind: `w5c= p58= m60= nr= d0= dl= dig=` is
            #    named words plus a 240-word digest, so it is not a word list either. Its proof is the
            #    2 048-case comparison plus `code_test.c`'s `test_model_update_matrices()`.
            # 51 TLS_CASE_INITUSER (AP-GE) is the entry-chain table walk: `n= lost= lr= clr= r31= lg=`
            #    - two call-log fields, three FRAME words and a log digest, none of which is memory the
            #    body wrote at a case address (the `.ctors` words are the CASE's, so recording them
            #    would compare the case with itself, trap (VVV)). Its proof is the 2 048-case
            #    comparison, `code_test.c`'s `test_init_user()`, `build/a6_third.py` (a third
            #    implementation of the whole line) and `build/a6_mutations.py`.
            # 52 TLS_CASE_HUDPROJ (AP-GG) is `cnt= g0= gl= dg= d0= dd= nr= w5c= rd= la= lt=` - the
            #    GLOBAL array (an order observable), the destination, the ROOT's recorder census and
            #    its written word, a 240-word digest and the lockon tail's two writes. Named fields
            #    plus three digests, so it is not a word list either. Its proof is the 2 048-case
            #    comparison, `code_test.c`'s `test_hud_project_world_points()`, and a THIRD reading
            #    (`build/a7_*`) that recomputes the whole line from the eight-row lattice.
            # 60 TLS_CASE_VIDMODE (AP-GP) is `v= hit= fs= ls= f= l= m0= m1= nb=` - nine NAMED fields,
            #    two of them inputs printed so the third reading can work from the case rather than
            #    from the lattice table. `f=` and `l=` are the two answers and the three poisons are
            #    the store extent, so a contiguous 16-word window would describe NONE of it. Its proof
            #    is the 2 048-case comparison, `code_test.c`'s `test_vi_pending_bits()`, the kind-60
            #    census and invariant in `build/a6_shape.py`, and `build/a15_third.py`.
            # 61 TLS_CASE_TEXEXT (AP-GQ) is `f= g= sel=` and the ANSWER IS THE RETURN WORD (field 2) -
            #    a GETTER writes no memory, so there is no region to describe and only three labels
            #    plus the return. Its proof is the 2 048-case comparison, `code_test.c`'s
            #    `test_texture_extent()`, the kind-61 census and invariant in `build/a6_shape.py`, and
            #    `build/a16_third.py`, which derives BOTH masks (this body's and its sister's) from the
            #    two retail texts and checks that they PARTITION the word.
            # 62 TLS_CASE_TEXEXT2 (AP-GR) is kind 61's SIBLING and the same payload shape: `f= g= sel=`
            #    plus the return word, because a GETTER writes no memory. Its own SPLIT is
            #    `f ^ 0x000FFC00`, so the two kinds have to stay separate even though the FIELDS are
            #    identical. Its proof is the 2 048-case comparison, `code_test.c`'s
            #    `test_texture_extent_hi()`, kind 62's census in `build/a6_shape.py` and `build/a17_third.py`.
            # 68 TLS_CASE_LIGHTATTN (AP-GW) has NO return word at all - the body is six `stfs` and a
            #    `blr` - so its line is fifteen NAMED fields: the seed selector, the six arguments and
            #    the six stored words plus the two boundary words. A fixture row holds sixteen words
            #    and would have to describe a 24-byte window whose ANSWER is the window; its proof is
            #    the 2 048-case comparison, `code_test.c`'s `test_gx_light_attn()`, the kind-68 census
            #    and invariants in `build/a6_shape.py`, `build/a22_third.py` (which re-derives the six
            #    displacements and the f1..f6 mapping from the RETAIL text) and `build/a22_mutations.py`.
            # 69 TLS_CASE_CAMPTR (AP-GX) is `v= d= nul=` plus the return word: a GETTER over TWO
            #    dereference levels at two DIFFERENT displacements (0x54 then 0x2C), so its line names
            #    three inputs and the answer and there is no contiguous region to describe. Its proof
            #    is the 2 048-case comparison, `code_test.c`'s `test_event_cam_ptr()`, the kind-69
            #    census in `build/a6_shape.py`, `build/a23_third.py` (which derives BOTH displacements
            #    and their ORDER from the retail text) and `build/a23_mutations.py`.
            # 70 TLS_CASE_GXLDIST (AP-GY) is `pat= arg= s1= s2= w1= w2= l1= h1= l2= h2=` - TWO answers
            #    at two displacements plus the two poison words around EACH, so the sixteen-word window
            #    a fixture row can hold describes none of it (the two fields are 0x3A8 apart). Its
            #    proof is the 2 048-case comparison, `code_test.c`'s `test_gx_light_dist()`, the
            #    kind-70 census and its six blindness sets in `build/a6_shape.py`, `build/a24_third.py`
            #    (which derives the DESTINATION mask from MB/ME, the SOURCE mask by rotating it back by
            #    SH, and asserts the source is the argument's low three bits) and `build/a24_mutations.py`.
            # 71 TLS_CASE_GXNEG (AP-GZ) is `sd= a= b= c= w0= w1= w2= lo= hi=`: THREE answers in a
            #    window plus the two poisons around it, so a sixteen-word row would describe neither
            #    the inputs nor the extent. Its proof is the 2 048-case comparison, `code_test.c`'s
            #    `test_gx_light_neg()`, the kind-71 census and its six blindness sets in
            #    `build/a6_shape.py`, `build/a25_third.py` (which derives the slot<-FPR mapping by
            #    REGISTER DATAFLOW and asserts the operation is a sign-bit flip) and
            #    `build/a25_mutations.py`.
            # 72 TLS_CASE_GXCURMTX (AP-HA) is `arg= s1= s2= w1= w2= l1= h1= l2= h2=`: TWO answers at
            #    two displacements (0x57C apart) plus the two poison words around EACH, so sixteen
            #    words describe none of it - the same reason as 70. Its proof is the 2 048-case
            #    comparison, `code_test.c`'s `test_gx_current_mtx()`, the kind-72 census and its
            #    blindness sets in `build/a6_shape.py` (which ASSERTS that the two AP-GY folds are
            #    invisible on every row at SH = 0), `build/a26_third.py` (which derives the mask from
            #    MB/ME, the SOURCE mask by rotating it back by SH, and survives SH = 0) and
            #    `build/a26_mutations.py`.
            # 73 TLS_CASE_GTXSCALE (AP-HB) is the same shape as 70 with different displacements
            #    (+0x254 and +0x5FC, 0x3A8 apart): two answers plus the two poison words around EACH,
            #    so the sixteen-word window a fixture row can hold describes none of it. Its proof is
            #    the 2 048-case comparison, `code_test.c`'s `test_gx_tex_scale()`, the kind-73 census
            #    and its blindness sets in `build/a6_shape.py` (which ASSERTS that both of AP-GY's
            #    folds are invisible on every row at SH = 16), `build/a27_third.py` (which derives the
            #    mask from MB/ME, the SOURCE mask by rotating it back by SH, and asserts
            #    `rotl(x,16) == rotr(x,16)` over all 32 bit positions) and `build/a27_mutations.py`.
            # 74 TLS_CASE_MEMREALLOC (AP-HD) is the field-record kind: `sd= old= sz= c= fl= w4= w1B0=
            #    head= ri= dg= fw= n= lost= lg=` - FOURTEEN fields, of which two are digests over a
            #    464-byte record at a FIXED image address and one is a digest of the CALL LOG. A
            #    fixture row holds sixteen words from ONE base address and can describe none of it;
            #    the log field in particular cannot be a memory window at all. Its proof is the
            #    2 048-case comparison, `code_test.c`'s `test_mem_realloc()` (which asserts the SIZE
            #    reaches the callee as a different recorded dispatch), the kind-74 census and its four
            #    derived blindness sets plus the two asserted claims in `build/a6_shape.py`,
            #    `build/a29_third.py` and `build/a28_mutations.py`.
            continue
        n = seen.get(kind, 0)
        if n >= per_kind:
            continue
        seen[kind] = n + 1
        vals = ['0x%s' % v for v in f[2:] if len(v) == 8]
        out.append('    { %d, %d, { %s } },' % (index, len(vals), ', '.join(vals)))
    out.append('    /* %d kind(s) covered */' % len(seen))
    return out


def write_fixture_table(lines):
    """Replace `s_fixture[]`'s interior in `port/code/code_test.c` in place.

    The markers are the declaration line and the first `};` after it, so running this twice is a
    no-op the second time and it can never duplicate the block (AP-FF trap (d)).
    """
    path = os.path.join(CODE, 'code_test.c')
    path = os.path.normpath(path)
    text = open(path, encoding='utf-8').read()
    head = 'static const fixture s_fixture[] = {'
    i = text.find(head)
    if i < 0:
        print('write-fixtures: could not find %r in %s' % (head, path))
        return 2
    j = text.find('\n};\n', i)
    if j < 0:
        print('write-fixtures: could not find the table terminator in %s' % path)
        return 2
    new = text[:i + len(head)] + '\n' + '\n'.join(lines) + text[j:]
    if new != text:
        open(path, 'w', encoding='utf-8', newline='\n').write(new)
        print('write-fixtures: %s rewritten' % path)
    else:
        print('write-fixtures: %s already current' % path)
    return 0


def emit_fixture_table(per_kind=3):
    lines = fixture_table_lines(per_kind)
    if lines is None:
        return 2
    print('\n'.join(lines))
    return 0


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--cases', type=int, default=2048)
    ap.add_argument('--keep', action='store_true', help='keep the generated outputs')
    ap.add_argument('--emit-fixtures', action='store_true',
                    help='print the fixture table for port/code/code_test.c and exit')
    ap.add_argument('--write-fixtures', action='store_true',
                    help='rewrite `s_fixture[]` in port/code/code_test.c in place (idempotent)')
    a = ap.parse_args()
    for p in (CC, CPU_SRC):
        if not os.path.exists(p):
            print('missing %s' % p)
            return 2

    if a.emit_fixtures or a.write_fixtures:
        # the fixture table is derived from the oracle's own output, so the oracle must run first
        oracle = build_oracle()
        print('built: oracle_ref (cpu.c model)')
        r = run([oracle])
        need(r.returncode == 0, 'oracle run', r)
        open(os.path.join(OUT, 'oracle.out'), 'w', encoding='utf-8',
             newline='\n').write('\n'.join((r.stdout or '').splitlines()) + '\n')
        if a.write_fixtures:
            lines = fixture_table_lines()
            if lines is None:
                return 2
            return write_fixture_table(lines)
        return emit_fixture_table()

    oracle = build_oracle()
    probe = build_probe()
    print('built: oracle_ref (cpu.c model) and code_probe (the port)')

    r = run([oracle])
    need(r.returncode == 0, 'oracle run', r)
    oracle_lines = (r.stdout or '').splitlines()
    r = run([probe])
    need(r.returncode == 0, 'probe run', r)
    probe_lines = (r.stdout or '').splitlines()

    if not a.keep:
        for fn in ('oracle.out', 'probe.out'):
            path = os.path.join(OUT, fn)
            if os.path.exists(path):
                os.remove(path)
    open(os.path.join(OUT, 'oracle.out'), 'w', encoding='utf-8',
         newline='\n').write('\n'.join(oracle_lines) + '\n')
    open(os.path.join(OUT, 'probe.out'), 'w', encoding='utf-8',
         newline='\n').write('\n'.join(probe_lines) + '\n')

    n = min(len(oracle_lines), len(probe_lines), a.cases)
    diff = 0
    first = []
    for i in range(n):
        if oracle_lines[i] != probe_lines[i]:
            diff += 1
            if len(first) < 8:
                first.append((i, oracle_lines[i], probe_lines[i]))
    print('cases compared: %d ; differing: %d' % (n, diff))
    for i, o, p in first:
        print('  case %d\n    reference %s\n    port      %s' % (i, o, p))
    if len(oracle_lines) != a.cases or len(probe_lines) != a.cases:
        print('  note: %d reference line(s), %d port line(s), %d requested'
              % (len(oracle_lines), len(probe_lines), a.cases))

    dbits, drefine = rsqrt_sensitivity()
    print('frsqrte (decision a): of 4 096 sampled positive inputs, the project estimate model and '
          'an exact 1/sqrt differ in the ESTIMATE for %d, and after the caller\'s Newton step '
          '(the refinement PSVECMag performs) for %d' % (dbits, drefine))
    return 0 if diff == 0 else 1


if __name__ == '__main__':
    sys.exit(main())
