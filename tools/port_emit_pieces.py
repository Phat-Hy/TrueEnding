"""Emit native piece bodies STRAIGHT FROM --plan --asm, refusing any piece whose instruction stream
contains something the translator does not model. The point is that no instruction is ever re-typed by
hand: the body is a mechanical rendering of the line the recompiler emitted, and the manifest row comes
from the same parse.

5c.46 AP-DB: the table now renders the paired-single load/store, the floating-point arithmetic, the
integer ALU and the prologue/load-store families by CALLING THE SAME CORE HELPERS THE RECOMPILED CHUNK
CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ... in tools/DolRecomp/src/cpu/cpu.h), so a body
cannot disagree with the reference about an instruction's semantics - the helper IS the reference's
implementation. Anything the table does not model is still REFUSED, never approximated.
"""
import re, sys

plan_path, out_c, prefix = sys.argv[1], sys.argv[2], sys.argv[3]

def parse(path):
    pieces, cur = {}, None
    badsites = set()
    for l in open(path, encoding='utf-8', errors='replace'):
        # 5c.46 AP-DG: an in-chunk `bl` whose CALLEE leaves the chunk cannot be absorbed. The plan
        # already says so per call site ("REFUSE: the callee LEAVES the chunk"), and until now only the
        # queue's class filter acted on it - so a `--fns` batch that named a `blocked` function emitted
        # the row anyway and the runner stopped the whole check with one INLINE-LEFT-CHUNK line
        # (measured on 0x8009C45C, whose piece holds THREE such calls). The emitter now refuses the
        # piece, which is where the rule belongs.
        mb = re.match(r'\s+(?:inline|tail)\s+([0-9A-F]{8})\s+->\s+0x[0-9A-F]{8}.*REFUSE:', l)
        if mb:
            badsites.add(mb.group(1))
            continue
        # 5c.46 AP-DI: the LOOP HAND-OVER, as the planner derived it from the emitted chunk.
        # `YIELD <site> <mnem> -> <head>  cond|always` is one BACK EDGE the body must hand over at;
        # `DC <addr> <n>` is the decrementer cost the chunk pays on ENTERING that label.
        my = re.match(r'\s+YIELD ([0-9A-F]{8})\s+(\S+)\s+->\s+0x([0-9A-F]{8})\s+(\S+)', l)
        if my and cur is not None:
            pieces[cur]['yield'][int(my.group(1), 16)] = (int(my.group(3), 16),
                                                          my.group(4).startswith('cond'))
            continue
        # 5c.46 AP-DL: the continuation an in-chunk call hands over at when the chunk's
        # `return_dispatch` test finds the decrementer exhausted. Printed per call site by the
        # planner; the emitter never types the value twice.
        mc = re.match(r'\s+CONT ([0-9A-F]{8})\s+->\s+0x([0-9A-F]{8})', l)
        if mc and cur is not None:
            pieces[cur]['cont'][int(mc.group(1), 16)] = int(mc.group(2), 16)
            continue
        md = re.match(r'\s+DC ([0-9A-F]{8}) (\d+)\s*$', l)
        if md and cur is not None:
            pieces[cur]['dc'][int(md.group(1), 16)] = int(md.group(2))
            continue
        # 5c.46 AP-DP: THE EDGE COST. A transfer that enters a counted-loop helper's span at an
        # INNER leader runs the function's inline copy of that leader, so it pays the leader's
        # block cost; the loop's own path (which the helper head already paid for) does not. The
        # label therefore carries no cost and this edge does - measured on row 0x80074FA4
        # (0x800751B0 `b 0x800751C0`, span 0x800751B4..0x800751C8, cost 3).
        mf = re.match(r'\s+FALLBACK ([0-9A-F]{8}) -> 0x([0-9A-F]{8})', l)
        if mf and cur is not None:
            pieces[cur]['fb'][int(mf.group(1), 16)] = int(mf.group(2), 16)
            continue
        me = re.match(r'\s+EDGE ([0-9A-F]{8}) ([0-9A-F]{8}) (\d+)\s*(?:#.*)?$', l)
        if me and cur is not None:
            pieces[cur]['edge'][int(me.group(1), 16)] = (int(me.group(2), 16), int(me.group(3)))
            continue
        m = re.match(r'\s*piece (\d+): pc 0x([0-9A-F]{8}) \.\. 0x([0-9A-F]{8})  (.*)$', l)
        if m:
            cur = m.group(2)
            rest = m.group(4)
            ib = re.search(r'\[\+\d+ in-block call\(s\): ([0-9A-F ]+)\]', rest)
            pieces[cur] = {'piece': int(m.group(1)), 'spc': m.group(2), 'end': m.group(3),
                           'rest': rest, 'ins': [], 'inblock': 'in-block' in rest,
                           'ibset': set(ib.group(1).split()) if ib else set(),
                           'yield': {}, 'fb': {}, 'dc': {}, 'cont': {}, 'edge': {}}
            continue
        m2 = re.match(r'\s{6}([0-9A-F]{8})  (\S+)\s*(.*)$', l)
        if m2 and cur is not None:
            pieces[cur]['ins'].append((m2.group(1), m2.group(2), m2.group(3).strip()))
        if l.strip().startswith('piece ') and cur and not m2:
            pass
    return pieces, badsites

IMM = r'(-?\d+)'
def reg(s): return int(s[1:])

# 5c.46 AP-DG: A STORE OUTSIDE THE JOURNALABLE REGIONS CANNOT BE PROBED, so the piece that makes one
# is refused here instead of at the gate. The probe runs the ORIGINAL, journals its stores and UNDOES
# them; a GX-FIFO write (0xCC008000) goes through the external hook, so it cannot be undone - the
# oracle leaves 36 words in the FIFO, the guest's command stream is corrupted, and the run turns black.
# Measured this session: one such row (0x800C0390, `lis r10,-13311` + `stfs f30,-32768(r10)`) cost a
# 5-minute gate that produced 24 697 NON-RAM-STORE calls, 0 draws and 11.5 M piece checks instead of
# 32.9 M. The EA is a lis-built constant in the standard idiom, so it can be computed here: track
# `lis`/`addi`/`li`/`mr` forward through the piece and refuse a store whose base is KNOWN and outside
# RAM. An unknown base is allowed, exactly as before - this only refuses what it can prove.
RAM_RANGES = ((0x80000000, 0x84000000),   # MEM1, 64 MiB
              (0x90000000, 0x94000000),   # MEM2, 64 MiB
              (0xE0000000, 0xE0010000))   # the locked L1 scratchpad (AP-DE)
# 5c.46 AP-ED: THE GX FIFO IS NOW EXPRESSIBLE, AND THIS IS WHY IT IS SAFE TO LET THROUGH.
#
# The refusal below exists because the probe's oracle runs the ORIGINAL, journals its stores and undoes
# them - and a write-gather-pipe store (0xCC008000..0xCC00803F) could not be undone: it went straight
# to the parser, which mutates global state once per byte, so the guest's command stream ended up
# carrying the original's bytes AND the body's and the frame went black (AP-DG measured 24 697
# NON-RAM-STORE calls, 0 draws). That is now fixed at the ONLY place that sees the whole stream:
# `gx_pipeline_feed_byte/feed_bytes` stop being parser entry points while a probe is in flight and
# CAPTURE instead - slot 0 the original's stream, slot 1 the body's - so the oracle's bytes are
# dropped rather than parsed, the two streams are compared byte for byte, and exactly one is published
# (recomp/gx_pipeline.c; host_runner.c's tls_probe_impl / tls_native_verify). The store therefore IS
# undoable: undoing it is discarding a capture, which is cheaper than any journal.
#
# WHAT IS STILL REFUSED: every other MMIO address. The defer covers the write-gather pipe and nothing
# else, so a store to a hardware register (VI 0xCC002000, DSP 0xCC005000, PI/PE) remains an
# irreversible side effect and stays a hazard.
FIFO_RANGES = ((0xCC008000, 0xCC008040),   # WGPIPE, normal
               (0xCD008000, 0xCD008040))   # WGPIPE, the second address window
# Kinds whose FIRST operand is a GPR destination: they kill a tracked constant for that register.
DEST_FIRST = frozenset((
    'lis', 'li', 'addi', 'addis', 'add', 'addic', 'addic.', 'subf', 'or', 'ori', 'and', 'andi.',
    'xor', 'xori', 'slw', 'srw', 'srawi', 'sraw', 'rlwinm', 'rlwimi', 'rlwinm.', 'cntlzw', 'cntlzw.',
    'lwz', 'lwzu', 'lbz', 'lbzu', 'lhz', 'lha', 'lhzu', 'lwzx', 'lbzx', 'lhzx', 'lhas', 'extsb',
    'extsb.', 'extsh', 'extsh.', 'divw', 'divwu', 'mullw', 'mulli', 'neg', 'mr', 'not', 'addze',
    'subf.', 'or.', 'and.', 'xor.', 'add.'))


def _journalable(ea):
    return any(lo <= ea < hi for lo, hi in RAM_RANGES)


def _fifo(ea):
    """True for a write-gather-pipe address: captured by the deferred feed, so the probe can undo it."""
    return any(lo <= ea < hi for lo, hi in FIFO_RANGES)


def store_hazard(ins):
    """Refuse a piece whose store has a LIS-BUILT base outside every journalable region.

    5c.46 AP-DH: the base must have come from a `lis` (a high-half constant) for the refusal to be
    sound. The first form of this rule refused ANY known base outside RAM, and a register whose
    tracked value had gone stale (a write the tracker does not model) then looked like a store to
    0x12 - which cost fn_804716B8 and fn_80081514 their rows. A small constant is never a real EA,
    so it is a tracking artifact, not evidence; the class this rule exists for (the GX FIFO at
    0xCC008000) is always `lis`-built, and that is still refused.

    5c.46 AP-ED: A REGISTER SELF-UPDATED MORE THAN ONCE CANNOT BE TRACKED LINEARLY. This walk is a
    single pass over the piece's INSTRUCTIONS, not over its reachable paths, so an instruction that
    a branch can reach twice - or that sits on two arms of one if - is applied twice to the same
    register. `GXLoadTexMtxImm` is the worked example: `lis r4,-13311` (0xCC010000) then
    `bc 4,2,0x806184AC` selects ONE of two arms, each of which opens with its own
    `addi r4, r4, -32768`. The linear walk applies BOTH, tracking 0xCC000000 on the second arm
    instead of 0xCC008000 - and refused six perfectly good `psq_st f5, 0(r4), 0, 0` on an address
    the code never forms. So a SECOND self-update of the same register drops it from `known`, and an
    unknown base is ALLOWED (the same conservative rule the paragraph above states). One self-update
    is unambiguous in a straight-line piece, so it still tracks: this only refuses to guess where the
    linear model provably double-counts. The runtime `NON-RAM-STORE` check is the backstop for
    anything this gives up at emit time.
    """
    known = {}
    selfupd = {}
    for addr, kind, ops in ins:
        parts = [x.strip() for x in ops.split(',')]
        if parts and parts[0].startswith('r') and kind in DEST_FIRST:
            d = parts[0]
            if kind == 'lis' and len(parts) > 1:
                try:
                    known[d] = ((int(parts[1], 0) & 0xFFFF) << 16, True)
                    selfupd.pop(d, None)
                    continue
                except ValueError:
                    pass
            elif kind in ('addi', 'addis') and len(parts) > 2 and parts[1] in known:
                if d == parts[1]:
                    selfupd[d] = selfupd.get(d, 0) + 1
                    if selfupd[d] > 1:
                        known.pop(d, None)      # AP-ED: see the docstring - do not guess
                        continue
                try:
                    delta = int(parts[2], 0) << (16 if kind == 'addis' else 0)
                    known[d] = ((known[parts[1]][0] + delta) & 0xFFFFFFFF, known[parts[1]][1])
                    continue
                except ValueError:
                    pass
            elif kind == 'li' and len(parts) > 1:
                try:
                    known[d] = (int(parts[1], 0) & 0xFFFFFFFF, False)
                    selfupd.pop(d, None)
                    continue
                except ValueError:
                    pass
            elif kind == 'mr' and len(parts) > 1 and parts[1] in known:
                known[d] = known[parts[1]]
                continue
            known.pop(d, None)
        if kind.startswith('st') or kind.startswith('psq_st'):
            m = re.search(r'(-?\d+)\(r(\d+)\)', ops)
            if m and kind not in ('stwu', 'stwu.'):
                k = known.get('r' + m.group(2), None)
                if k is not None and k[1]:
                    ea = (k[0] + int(m.group(1))) & 0xFFFFFFFF
                    if _fifo(ea):
                        continue   # AP-ED: the GX FIFO is captured by the deferred feed, not lost
                    if not _journalable(ea):
                        return '%s at 0x%08X is outside every journalable region (the FIFO/MMIO ' \
                               'cannot be undone by the probe)' % (kind, ea)
    return None


class Refuse(Exception): pass

# 5c.46 AP-DH: THE BRANCH FAMILY. A piece that contains a branch is a REGION (port_split_bl.region_of),
# not a range: the original's block followed the branch inside one C call, so the body must render the
# whole reachable set as C control flow. Every shape below is copied from the code the RECOMPILER
# emitted for the same instruction (the chunk files), not from the ISA manual:
#   cmpwi/cmplw/...  write CR0 as `cr_bits << 28` with LT=8 GT=4 EQ=2 and SO from xer bit 31
#   bc BO,BI,t       BO=12 branches when CR[BI] is SET, BO=4 when it is CLEAR, BO=16 decrements CTR
#   bclr BO,BI       the same test, to LR
# BI is the absolute CR bit (4*field+bit), and the chunk tests it as `cr & (0x80000000u >> BI)`.
CR_SET_FIELDS = {'cror': '|', 'crorc': '|', 'crxor': '^', 'crand': '&', 'crandc': '&',
                 'creqv': '==', 'crnand': '&', 'crnor': '|', 'crxnor': '^'}
CR_MNEMS = ('cror', 'crorc', 'crxor', 'crand', 'crandc', 'creqv', 'crnand', 'crnor')
CMP_MNEMS = ('cmpwi', 'cmpw', 'cmplwi', 'cmplw', 'cmpi', 'cmp', 'cmpli', 'cmpl')
# The record forms the integer table below must set CR0 for (the chunk does; a later `bc` reads it).
REC0 = ('srawi.', 'sraw.', 'neg.', 'extsb.', 'extsh.', 'add.', 'subf.', 'and.', 'or.', 'xor.',
        'cntlzw.', 'mullw.', 'addic.', 'adde.', 'subfe.')


def _cr0_lines(expr, shift=28):
    """The chunk's CR0/CRn update, verbatim (see `neg.` / `extsb.` in any chunk file)."""
    return ['    { u32 cr_bits = 0; s32 cr_value = (s32)(%s);' % expr,
            '      if (cr_value < 0)  cr_bits |= 0x8u;',
            '      if (cr_value > 0)  cr_bits |= 0x4u;',
            '      if (cr_value == 0) cr_bits |= 0x2u;',
            '      cr_bits |= (cpu->xer >> 31) & 1u;',
            '      cpu->cr = (cpu->cr & 0x%08Xu) | (cr_bits << %du); }'
            % ((~(0xF << shift)) & 0xFFFFFFFF, shift)]


def _cr_test(bo, bi):
    """The C condition of a `bc`/`bclr`, decoded the way the RECOMPILER decodes it.

    5c.46 AP-EE: this was a four-literal table (12 / 4 / 16 / 18) that refused everything else, and
    that table — not a mechanism — is what kept `memcpy` (0.322 %, the last reachable row above 0.3 %)
    off the board under the name "the last branch form, `bc BO=13`". The BO field is not a list of
    mnemonics: it is FOUR INDEPENDENT BITS, and DolRecomp decodes them one at a time —
    `tools/DolRecomp/src/ir/dolir_builder.c:257-275` (`branch_condition`) rendered by
    `src/backend/emitter.c:290-309` (`emit_branch_condition`):

        0x04 set  -> the CTR half is IGNORED (no decrement at all: `ctr_ok = true`)
        0x10 set  -> the CR  half is IGNORED (`cr_ok = true`)
        0x02 set  -> the `CTR != 0` test is INVERTED (`bdz`)
        0x08 set  -> the CR polarity is TRUE (branch if the bit is set) instead of FALSE
        (0x01      -> a branch HINT; the renderer touches neither half, i.e. it is dropped)

    So BO=13 (0x08|0x04|0x01) is `bt` with NO CTR test — the same condition as BO=12 — and BO=5 is
    the same as BO=4. The chunk's own text at memcpy 0x80006334 / 0x80006498 is the check:

        // 80006334: bc    13, 2, 0x80006360
        bool ctr_ok = true;
        bool cr_ok = (((ctx->cr & 0x20000000u) != 0) == true);

    which is byte-for-byte what this function now returns for (13, 2). Copying the DECODE rather than
    adding 13 to a table is the difference between one line and the next BO value being a refusal.
    """
    ctr_ignored = (bo & 0x04) != 0
    cond_ignored = (bo & 0x10) != 0
    if ctr_ignored and cond_ignored:
        raise Refuse('bc BO=%d (both halves ignored: an unconditional form is spelled `b`)' % bo)
    halves = []
    if not ctr_ignored:
        halves.append('(--cpu->ctr) %s 0u' % ('==' if (bo & 0x02) else '!='))
    if not cond_ignored:
        halves.append('(cpu->cr & 0x%08Xu) %s 0u'
                      % (0x80000000 >> bi, '!=' if (bo & 0x08) else '=='))
    # The CTR half stays FIRST: its decrement is a side effect the original performed on every pass,
    # and `&&` short-circuiting never skips it (the CR half is a pure read).
    return ' && '.join(halves)


def _bc_operands(ops, want_target):
    """(BO, BI, target) for `bc BO, BI[, target]` or `bclr BO, BI`."""
    parts = [x.strip() for x in ops.split(',')]
    if len(parts) < 2:
        raise Refuse('bc operand shape: ' + ops)
    bo, bi = int(parts[0], 0), int(parts[1], 0)
    tgt = None
    if want_target:
        if not parts[2].startswith('0x'):
            raise Refuse('bc without a numeric target: ' + ops)
        tgt = int(parts[2], 16)
    return bo, bi, tgt


def _ea_of_ops(base, off):
    return ea_of(base, off)

def ea_of(base, off):
    """PowerPC effective address: rA == 0 means the literal offset, else gpr[rA] + offset."""
    b = 0 if base == 'r0' else reg(base)
    if b == 0:
        return '(u32)(s32)%d' % off
    return 'cpu->gpr[%d] + (u32)(s32)%d' % (b, off)

def _fp_avail(pc):
    """5c.46 AP-EE: THE CHUNK'S FP GUARD IS A GUEST MSR WRITE, NOT A TEST.

    Every FP instruction in every chunk is preceded by

        if (!ppc_fp_available_inline(ctx, <pc>)) return;

    and in THIS core that helper is not an availability check at all
    (`tools/DolRecomp/src/cpu/cpu.c`):

        bool ppc_fp_available(CPUState* cpu, u32 cia) { cpu->msr |= 0x00002000u; return true; }

    i.e. it FORCES MSR[FP] ON and never fails. So the "guard" is a guest-visible register write, and a
    body that omits it diverges on exactly the calls that enter with FP DISABLED (353 209 guarded
    sites, `lfs` 109 042 / `stfs` 96 524 / `lfd` 12 728 / `stfd` 8 406 / ...).

    Measured, and it is the register comparison that caught it: `memcpy`'s row disagreed on **msr**
    on 6 of 502 139 calls (first=msr) while pc, lr and EVERY store agreed - because the only thing the
    two runs differed in was the bit the oracle's guard had turned on. It is rendered as the call,
    not as `cpu->msr |= 0x2000u`, so the body asks the same helper the chunk asks (AP-CG's rule) and
    follows the core if the helper ever grows a real FPU-unavailable exception; `ppc_fp_available_
    inline` is a `static inline` in cpu/cpu.h, which every body already includes.
    """
    return ('    ppc_fp_available_inline(cpu, 0x%s);   /* the chunk\'s FP guard: in this core it '
            'SETS MSR[FP] and never fails */' % pc)


# 5c.46 AP-EO: THE GUARD BELONGS TO EVERY FP INSTRUCTION, NOT JUST THE LOADS AND STORES.
#
# AP-EE added it at the four places the emitter rendered an FP memory access, from the defect it had
# caught (`memcpy`'s row disagreed on **msr** on 6 of 502 139 calls). But the CHUNK guards every FP
# instruction - `tools/DolRecomp/src/backend/emitter.c` puts the test in front of the instruction
# whenever `ppc_op_uses_fpu(inst->op)`, which is the whole decoder range `PPC_OP_STFIWX..PPC_OP_PS_SEL`
# - so a body whose FP site is ARITHMETIC (`fadds`, `fcmpo`, `fmr`, `frsp`, a paired-single op, a
# `psq_l`) still omitted the MSR write, and the class was as live as the one AP-EE fixed.
#
# The set below is not guessed: it is read off the chunk text, one mnemonic per guarded site, over all
# 459 chunk files - **353 209 guarded sites, 70 distinct mnemonics** (lfs 109 042, stfs 96 524,
# `psq_st` 27 636, `psq_l` 26 798, lfd 12 728, `fsubs` 12 548, `fcmpo` 11 799, `fmuls` 10 258,
# `fadds` 8 932, `stfd` 8 406, `fmr` 8 030, ... down to `stfdx` 1). Anything in this list that the
# emitter cannot render is refused by the table anyway, so a guard on it costs nothing.
FP_GUARD_MNEMS = frozenset("""
lfs stfs lfd stfd lfsu stfsu lfdu stfdu lfsx stfsx lfdx stfdx lfsux stfsux lfdux stfdux
psq_l psq_st psq_lu psq_stu psq_lx psq_stx psq_lux psq_stux
fadd fadds fsub fsubs fmul fmuls fdiv fdivs fmadd fmadds fmsub fmsubs fnmadd fnmadds fnmsub fnmsubs
fsel fres frsqrte fmr fneg fabs fnabs frsp fctiw fctiwz fcmpo fcmpu mffs mtfsf mtfsb0 mtfsb1
ps_add ps_sub ps_mul ps_div ps_madd ps_msub ps_nmadd ps_nmsub ps_muls0 ps_muls1 ps_madds0 ps_madds1
ps_sum0 ps_sum1 ps_sel ps_mr ps_neg ps_abs ps_nabs ps_merge00 ps_merge01 ps_merge10 ps_merge11
ps_cmpo0 ps_cmpo1 ps_cmpu0 ps_cmpu1 ps_res ps_rsqrte
""".split())


def emit(pc, kind, ops, body, callee, cont, ins_list, ibset=frozenset(), last=False, region=None,
         fbset=None):
    """Render one instruction, converting any operand-parse surprise into an honest refusal."""
    # 5c.46 AP-EO: the chunk's FP guard goes before EVERY FP instruction. It is appended here, at the
    # single entry point, so it always lands after the label and the chunk's own
    # `cpu->downcount -= N;` (both written by the caller) and immediately before the instruction -
    # exactly where the chunk puts it. A refusal discards the whole body, guard included.
    if kind in FP_GUARD_MNEMS:
        body.append(_fp_avail(pc))
    try:
        _emit(pc, kind, ops, body, callee, cont, ins_list, ibset, last, region, fbset)
    except AttributeError:
        raise Refuse(kind + ' ' + ops)


_TGT = re.compile(r'0x([0-9A-F]{8})$')


def _last_target(ops):
    m = _TGT.search(ops.strip())
    return int(m.group(1), 16) if m else None


def _emit(pc, kind, ops, body, callee, cont, ins_list, ibset=frozenset(), last=False, region=None,
          fbset=None):
    """Append C lines for one instruction. kind is the mnemonic."""
    if kind == 'mr':
        m = re.match(r'r(\d+), r(\d+)$', ops)
        d, a = int(m.group(1)), int(m.group(2))
        if d != a:
            body.append('    cpu->gpr[%d] = cpu->gpr[%d];   /* mr %s */' % (d, a, ops))
        return
    if kind == 'or':
        m = re.match(r'r(\d+), r(\d+), r(\d+)$', ops)
        d, a, b = (int(x) for x in m.groups())
        if a == b:
            if d != a:
                body.append('    cpu->gpr[%d] = cpu->gpr[%d];   /* or %s */' % (d, a, ops))
        else:
            body.append('    cpu->gpr[%d] = cpu->gpr[%d] | cpu->gpr[%d];   /* or %s */'
                        % (d, a, b, ops))
    elif kind == 'li':
        m = re.match(r'r(\d+), ' + IMM + '$', ops)
        d, v = int(m.group(1)), int(m.group(2))
        body.append('    cpu->gpr[%d] = %du;   /* li r%d,%d */' % (d, v & 0xFFFFFFFF, d, v))
    elif kind in ('lis', 'addis'):
        # lis rD,imm == addis rD,0,imm: the 16-bit immediate shifted into the high half.
        m = re.match(r'r(\d+), ' + IMM + '$', ops) if kind == 'lis' else \
            re.match(r'r(\d+), r(\d+), ' + IMM + '$', ops)
        if kind == 'lis':
            d, a, v = int(m.group(1)), 0, int(m.group(2))
        else:
            d, a, v = int(m.group(1)), int(m.group(2)), int(m.group(3))
        w = (v << 16) & 0xFFFFFFFF
        if a == 0:
            body.append('    cpu->gpr[%d] = 0x%08Xu;   /* %s r%d,%d */' % (d, w, kind, d, v))
        else:
            body.append('    cpu->gpr[%d] = cpu->gpr[%d] + 0x%08Xu;   /* %s r%d,r%d,%d */'
                        % (d, a, w, kind, d, a, v))
    elif kind == 'addi':
        m = re.match(r'r(\d+), r(\d+), ' + IMM + '$', ops)
        d, a, v = int(m.group(1)), int(m.group(2)), int(m.group(3))
        if a == 0:
            body.append('    cpu->gpr[%d] = %du;   /* addi r%d,0,%d */' % (d, v & 0xFFFFFFFF, d, v))
        else:
            body.append('    cpu->gpr[%d] = cpu->gpr[%d] + %du;   /* addi r%d,r%d,%d */' % (d, a, v & 0xFFFFFFFF, d, a, v))
    elif (kind.rstrip('.') in ('add', 'subf', 'and', 'andc', 'orc', 'xor', 'nor', 'slw', 'srw',
                               'sraw')
          and kind in ('add', 'subf', 'and', 'andc', 'orc', 'xor', 'nor', 'slw', 'srw', 'sraw',
                       'add.', 'subf.', 'and.', 'andc.', 'orc.', 'xor.', 'nor.',
                       'slw.', 'srw.', 'sraw.')):
        # 5c.46 AP-ED: THE RECORD FORMS OF THE WHOLE ALU ROW (`add.`, `subf.`, `and.`, `or.`,
        # `xor.`, `nor.`, `andc.`, `slw.`, `srw.`, `sraw.`) WERE UNREACHABLE, exactly like `mullw.`
        # was: `REC0` lists them and no arm handled the dot, so they refused. `strcmp` (0.052 %),
        # `fn_80625110` (0.078 %) and `GXSetTevOrder`'s neighbour all refuse on ONE of them, and a
        # record form's CR0 is a guest register a following `bc` reads - so the dot is now stripped
        # to select the operation and the CR0 write is added once, after whatever shape the base
        # form emits. `andc` is new too: `gpr[D] = gpr[A] & ~gpr[B]`, the chunk's own text at
        # `// 806824C4: andc r5, r5, r7` -> `ctx->gpr[5] = ctx->gpr[5] & ~ctx->gpr[7];`.
        rec = kind.endswith('.')
        base = kind[:-1] if rec else kind
        m = re.match(r'r(\d+), r(\d+), r(\d+)$', ops)
        if not m: raise Refuse(ops)
        d, a, b = (int(x) for x in m.groups())
        A, B = 'cpu->gpr[%d]' % a, 'cpu->gpr[%d]' % b
        if base == 'add':
            C = '%s + %s' % (A, B)
        elif base == 'subf':
            C = '%s - %s' % (B, A)
        elif base == 'and':
            C = '%s & %s' % (A, B)
        elif base == 'andc':
            C = '%s & ~%s' % (A, B)
        elif base == 'orc':
            # 5c.46 AP-CH: `orc rD,rA,rB` is `gpr[D] = gpr[A] | ~gpr[B]` - the chunk's own text at
            # `// 80091724: orc r4, r4, r5` -> `ctx->gpr[4] = ctx->gpr[4] | ~ctx->gpr[5];`. It was the
            # single piece of font_renderString (0.507 %) that still refused, and `u32 | ~u32` is exact
            # in C for a 32-bit operand (no promotion surprise, unlike a sub-word form).
            C = '%s | ~%s' % (A, B)
        elif base == 'xor':
            C = '%s ^ %s' % (A, B)
        elif base == 'nor':
            C = '~(%s | %s)' % (A, B)
        elif base == 'slw':
            body.append('    { u32 sh = %s & 63u; cpu->gpr[%d] = (sh > 31u) ? 0u : (%s << sh); }'
                        '   /* slw %s */' % (B, d, A, ops))
            if rec:
                body += _cr0_lines('cpu->gpr[%d]' % d)
            return
        elif base == 'srw':
            body.append('    { u32 sh = %s & 63u; cpu->gpr[%d] = (sh > 31u) ? 0u : (%s >> sh); }'
                        '   /* srw %s */' % (B, d, A, ops))
            if rec:
                body += _cr0_lines('cpu->gpr[%d]' % d)
            return
        else:
            # 5c.46 AP-DV: `sraw` SETS CA TOO (see the srawi branch above for the measurement and
            # the emission's shape). The record form already did this; the plain form did not.
            body.append('    { u32 sh = %s & 63u; u32 value = %s; bool ca = false;' % (B, A))
            body.append('      if (sh > 31u) { cpu->gpr[%d] = (value & 0x80000000u) ? 0xFFFFFFFFu'
                        ' : 0u; ca = (value & 0x80000000u) != 0; }' % d)
            body.append('      else { cpu->gpr[%d] = (u32)((s32)value >> sh); ca = sh == 0u ? false'
                        ' : ((value & 0x80000000u) && ((value << (32u - sh)) != 0)); }' % d)
            body.append('      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }'
                        '   /* sraw %s */' % ops)
            if rec:
                body += _cr0_lines('cpu->gpr[%d]' % d)
            return
        body.append('    cpu->gpr[%d] = %s;   /* %s %s */' % (d, C, kind, ops))
        if rec:
            body += _cr0_lines('cpu->gpr[%d]' % d)
    elif kind in ('divw', 'divwu', 'divw.', 'divwu.'):
        # 5c.46 AP-ED: THE DIVIDES WERE IN `DEST_FIRST` AND NOWHERE ELSE, so `divw`/`divwu` refused
        # outright - `fn_80683BB0` (0.157 %) refuses on `divwu r24, r0, r17` alone. Both forms are the
        # CHUNK'S OWN text, copied verbatim: `// 80683C4C: divwu r24, r0, r17` ->
        # `{ u32 divisor = gpr[17]; gpr[24] = divisor == 0 ? 0u : gpr[0] / divisor; }`, and
        # `// 80016EAC: divw r0, r3, r28` -> the signed form, which also has to reproduce the
        # 0x80000000 / -1 overflow case (the result is the dividend's sign, not a trap).
        rec = kind.endswith('.')
        base = kind[:-1] if rec else kind
        m = re.match(r'r(\d+), r(\d+), r(\d+)$', ops)
        if not m: raise Refuse(ops)
        d, a, b = (int(x) for x in m.groups())
        if base == 'divw':
            body.append('    { s32 dividend = (s32)cpu->gpr[%d]; s32 divisor = (s32)cpu->gpr[%d];'
                        % (a, b))
            body.append('      bool ov = divisor == 0 || ((u32)dividend == 0x80000000u &&'
                        ' divisor == -1);')
            body.append('      cpu->gpr[%d] = ov ? ((dividend < 0) ? 0xFFFFFFFFu : 0u)'
                        ' : (u32)(dividend / divisor); }   /* %s %s */' % (d, kind, ops))
        else:
            body.append('    { u32 divisor = cpu->gpr[%d]; cpu->gpr[%d] = divisor == 0 ? 0u'
                        ' : cpu->gpr[%d] / divisor; }   /* %s %s */' % (b, d, a, kind, ops))
        if rec:
            body += _cr0_lines('cpu->gpr[%d]' % d)
    elif kind in ('ori', 'oris', 'andi.', 'andis.', 'xori', 'xoris'):
        # The plan prints this family's immediate as HEX (`xoris r4, r28, 0x8000`) and the arithmetic
        # family's as decimal, so both forms are accepted here - the staged-int idiom's xoris is the
        # one that matters, and refusing it cost every `(f32)(u32)` piece.
        m = re.match(r'r(\d+), r(\d+), (-?(?:0x[0-9A-Fa-f]+|\d+))$', ops)
        d, a, v = int(m.group(1)), int(m.group(2)), int(m.group(3), 0) & 0xFFFFFFFF
        # The `-is` forms take the immediate in the HIGH half (bits 16..31) and the plain forms in the
        # LOW half. Getting this wrong is invisible in a survey and shows up as one 0x8000 difference in
        # guest memory: `xoris r3,r3,0x8000` on a staged int stored 0x0082CD.. where the oracle stored
        # 0x8002CD.. (MISMATCH-MEM at 0x80898FD6, AP-DD), which is what the gate is for.
        if kind in ('oris', 'xoris', 'andis.'): v = (v << 16) & 0xFFFFFFFF
        op = {'ori': '|', 'oris': '|', 'xori': '^', 'xoris': '^', 'andi.': '&', 'andis.': '&'}[kind]
        body.append('    cpu->gpr[%d] = cpu->gpr[%d] %s 0x%08Xu;   /* %s %s */'
                    % (d, a, op, v, kind, ops))
        # 5c.46 AP-DH: `andi.`/`andis.` are ALWAYS record forms - they set CR0, and a `bc` that tests
        # CR0 immediately after them is how this game tests a flag bit. The table did not write CR0
        # here, which was invisible while no piece could contain a branch; the first region batch
        # exposed it (0x80013E14 `rlwinm.` then a CR0 test).
        if kind in ('andi.', 'andis.'):
            body += _cr0_lines('cpu->gpr[%d]' % d)
    elif kind in ('addic', 'addic.'):
        # 5c.46 AP-DM: `addic` SETS CA, AND THE TABLE LEFT IT OUT. The old note said "only adde/subfe
        # READ it and both are refused" - which stopped being true when `subfe` was rendered, and was
        # never true of a guest that reads XER itself. The register check found it on a five-session-old
        # row: XER 0x20000000 in the body against 0 in the chunk, on 320 183 calls (row 0x800ED42C).
        # The chunk's own shape is a 64-bit sum with CA taken from bit 32, so that is what is emitted.
        m = re.match(r'r(\d+), r(\d+), ' + IMM + '$', ops)
        d, a, v = int(m.group(1)), int(m.group(2)), int(m.group(3))
        body.append('    { u64 tls_res = (u64)cpu->gpr[%d] + (u64)(u32)(s32)%du;' % (a, v))
        body.append('      cpu->gpr[%d] = (u32)tls_res;' % d)
        body.append('      cpu->xer = (cpu->xer & ~0x20000000u) | '
                    '(((u32)(tls_res >> 32) & 1u) << 29); }   /* %s %s */' % (kind, ops))
        if kind == 'addic.':
            body += _cr0_lines('cpu->gpr[%d]' % d)
    elif kind in ('and.', 'or.', 'nor.', 'xor.'):
        m = re.match(r'r(\d+), r(\d+), r(\d+)$', ops)
        d, a, b = (int(x) for x in m.groups())
        op = {'and.': '&', 'or.': '|', 'nor.': '~(', 'xor.': '^'}[kind]
        if kind == 'nor.':
            C = '~(%s | %s)' % ('cpu->gpr[%d]' % a, 'cpu->gpr[%d]' % b)
        else:
            C = '%s %s %s' % ('cpu->gpr[%d]' % a, op, 'cpu->gpr[%d]' % b)
        body.append('    cpu->gpr[%d] = %s;   /* %s %s */' % (d, C, kind, ops))
        body += _cr0_lines('cpu->gpr[%d]' % d)      # 5c.46 AP-DH: the record bit sets CR0
    elif kind == 'mfcr':
        m = re.match(r'r(\d+)$', ops)
        body.append('    cpu->gpr[%d] = cpu->cr;   /* mfcr r%d */' % (int(m.group(1)), int(m.group(1))))
    elif kind == 'sthux':
        m = re.match(r'r(\d+), r(\d+), r(\d+)$', ops)
        s, a, b = (int(x) for x in m.groups())
        body.append('    { u32 ea = cpu->gpr[%d] + cpu->gpr[%d]; mem_write16(cpu, ea,'
                    ' (u16)cpu->gpr[%d]); cpu->gpr[%d] = ea; }   /* sthux %s */'
                    % (a, b, s, a, ops))
    elif kind in ('not', 'neg'):
        m = re.match(r'r(\d+), r(\d+)$', ops)
        d, a = int(m.group(1)), int(m.group(2))
        body.append('    cpu->gpr[%d] = %s;   /* %s %s */'
                    % (d, ('~cpu->gpr[%d]' % a) if kind == 'not' else ('0u - cpu->gpr[%d]' % a), kind, ops))
    elif kind in ('mulli', 'mullw', 'mullw.', 'mulhw', 'mulhwu'):
        if kind == 'mulli':
            m = re.match(r'r(\d+), r(\d+), ' + IMM + '$', ops)
            d, a, v = int(m.group(1)), int(m.group(2)), int(m.group(3))
            body.append('    cpu->gpr[%d] = (u32)((s32)cpu->gpr[%d] * %d);   /* mulli %s */'
                        % (d, a, v, ops))
        else:
            m = re.match(r'r(\d+), r(\d+), r(\d+)$', ops)
            d, a, b = (int(x) for x in m.groups())
            if kind in ('mullw', 'mullw.'):
                C = '(u32)((s32)cpu->gpr[%d] * (s32)cpu->gpr[%d])' % (a, b)
            elif kind == 'mulhw':
                C = '(u32)(((s64)(s32)cpu->gpr[%d] * (s64)(s32)cpu->gpr[%d]) >> 32)' % (a, b)
            else:
                C = '(u32)(((u64)cpu->gpr[%d] * (u64)cpu->gpr[%d]) >> 32)' % (a, b)
            body.append('    cpu->gpr[%d] = %s;   /* %s %s */' % (d, C, kind, ops))
            # 5c.46 AP-ED: `mullw.` IS A RECORD FORM, and it was listed in REC0 with no arm in the
            # table above, so it refused. The chunk renders it as the s64 product, the low word into
            # rD, then CR0 from that result - checked against chunk_0388's
            # `806147F0: mullw. r5, r5, r4`, which is the instruction GXBegin's own piece refused on
            # once the FIFO store hazard was lifted. CR0 is a guest register like any other.
            if kind.endswith('.'):
                body += _cr0_lines('cpu->gpr[%d]' % d)
    elif kind == 'srawi':
        m = re.match(r'r(\d+), r(\d+), (\d+)$', ops)
        d, a, sh = (int(x) for x in m.groups())
        # 5c.46 AP-DV: `srawi` SETS CA, AND THE TABLE ONLY DID SO FOR THE RECORD FORM. The chunk's
        # own model (backend/emitter.c, PPC_OP_SRAWI) computes CA as "a 1 shifted out of a negative
        # value", i.e. (value & 0x80000000) && (value << (32 - sh)) != 0, and writes XER for the
        # PLAIN form too. Without it a body leaves the guest's CA at whatever the last adde/subfe/
        # addic put there and the next `addze` in the SAME block adds the wrong carry - measured on
        # row 0x800ABDA8 (r4 = 0x51 against the chunk's 0x50 on all 1 308 calls, with r31 and the
        # boundary XER both EQUAL, so no boundary comparison could see it). Bodies already on disk
        # were repaired by tools/port_fix_sraw_srawi_ca.py.
        body.append('    { u32 value = cpu->gpr[%d];' % a)
        body.append('      cpu->gpr[%d] = (u32)((s32)value >> %du);' % (d, sh))
        body.append('      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && '
                    '((value << (32u - %du)) != 0)) ? 0x20000000u : 0u); }   /* srawi %s */'
                    % (sh, ops))
    elif kind in ('stw', 'stb', 'sth', 'stfs', 'stfd', 'stwu', 'stwux', 'stbu', 'sthu', 'stfdu',
                   'stfsu', 'stfsux'):
        # 5c.46 AP-DI: THE UPDATE FORM WRITES rA, NOT THE INDEX REGISTER. `stwux rS, rA, rB` stores at
        # rA + rB and then sets rA = the address; the table used to assign it to rB (the third operand),
        # which is a silent register corruption that no r3/pc check can see. It cost 534 stores of a
        # 64-byte block copy: the copy loop's index register was clobbered, so the BODY copied less
        # than the ORIGINAL and the store comparison named it (row 0x800BEDE4, one call in 6 136 - the
        # only one that ran the loop to completion, because every other dispatch reached it with an
        # exhausted decrementer and handed the head over first).
        #
        # 5c.46 AP-CF: `stbu` IS THE BYTE FORM of `stwu` - EA from rA, store rS, THEN rA = EA - and it
        # is what three hot SDK leaves were refused on (`__fill_mem` alone carries 3.868 % of all
        # sampled dispatches). The rendering is the chunk's own, instruction for instruction:
        #     u32 ea = ctx->gpr[A] + (u32)(s32)(d);
        #     mem_write8(ctx, ea, (u8)ctx->gpr[S]);
        #     ctx->gpr[A] = ea;
        # mem_write8 already calls tls_store_note, so the body does not add a second note (the
        # chunk's extra note carries the pc; the bodies' convention is the note the helper makes).
        if kind in ('stfs', 'stfd', 'stfdu'):
            pass   # 5c.46 AP-EO: the guard is emitted once, in emit(), for every FP mnemonic
        if kind == 'stwu':
            m = re.match(r'r(\d+), ' + IMM + r'\((r\d+)\)$', ops)
            s, off, base = int(m.group(1)), int(m.group(2)), m.group(3)
            ea, upd = ea_of(base, off), reg(base)
        elif kind in ('stbu', 'sthu', 'stfdu', 'stfsu'):
            # 5c.46 AP-EE: `stfdu` is the FLOAT-DOUBLE form and it was the second refusal `memcpy`
            # revealed once the `bc 13` decode landed. The chunk at 0x800064D8 is the whole rule:
            #     u32 ea = ctx->gpr[12] + (u32)(s32)(-32);
            #     mem_write64(ctx, ea, dolrecomp_f64_to_bits(ctx->fpr[4]));
            #     tls_store_note(...); ctx->gpr[12] = ea;      <- the UPDATE, on rA
            # i.e. exactly `stfd` + the rA update of `stwu` (AP-DI's rule, not a new one).
            # 5c.46 AP-EQ (BATCH 3): `stfsu` is the single form (`stfs` + the same update), which
            # `fn_80236B84` and `msg_drawText` are refused on.
            m = re.match(r'([rf])(\d+), ' + IMM + r'\((r\d+)\)$', ops)
            if not m:
                raise Refuse(ops)
            c, s, off, base = m.group(1), int(m.group(2)), int(m.group(3)), m.group(4)
            if base == 'r0':
                raise Refuse('%s with rA = 0' % kind)   # reserved by the ISA: no address, no update
            ea, upd = ea_of(base, off), reg(base)
        elif kind in ('stwux', 'stfsux'):
            # 5c.46 AP-EQ (BATCH 3): the INDEXED update forms - `stfsux f0, r6, r19` is
            # `ea = gpr[A] + gpr[B]; store; gpr[A] = ea`, the chunk's own shape.
            m = re.match(r'([rf])(\d+), r(\d+), r(\d+)$', ops)
            if not m:
                raise Refuse(ops)
            c, s, a, b = m.group(1), int(m.group(2)), int(m.group(3)), int(m.group(4))
            if a == 0:
                raise Refuse('%s with rA = 0' % kind)
            ea, upd = 'cpu->gpr[%d] + cpu->gpr[%d]' % (a, b), a
        else:
            m = re.match(r'([rf])(\d+), ' + IMM + r'\((r\d+)\)$', ops)
            if not m: raise Refuse(ops)
            c, s, off, base = m.group(1), int(m.group(2)), int(m.group(3)), m.group(4)
            ea, upd = ea_of(base, off), None
        if upd is not None:
            if kind == 'stbu':
                body.append('    { u32 ea = %s; mem_write8(cpu, ea, (u8)cpu->gpr[%d]);'
                            ' cpu->gpr[%d] = ea; }   /* stbu r%d,%d(%s) */'
                            % (ea, s, upd, s, off, base))
            elif kind == 'sthu':
                body.append('    { u32 ea = %s; mem_write16(cpu, ea, (u16)cpu->gpr[%d]);'
                            ' cpu->gpr[%d] = ea; }   /* sthu r%d,%d(%s) */'
                            % (ea, s, upd, s, off, base))
            elif kind == 'stfdu':
                body.append('    { u32 ea = %s; tls_stf64(cpu, ea, cpu->fpr[%d]);'
                            ' cpu->gpr[%d] = ea; }   /* stfdu f%d,%d(%s) */'
                            % (ea, s, upd, s, off, base))
            elif kind in ('stfsu', 'stfsux'):
                body.append('    { u32 ea = %s; tls_stf32(cpu, ea, (f32)cpu->fpr[%d]);'
                            ' cpu->gpr[%d] = ea; }   /* %s %s */'
                            % (ea, s, upd, kind, ops))
            else:
                body.append('    { u32 ea = %s; mem_write32(cpu, ea, cpu->gpr[%d]); cpu->gpr[%d] = ea; }'
                            '   /* %s %s */' % (ea, s, upd, kind, ops))
            return
        if kind == 'stw':
            body.append('    mem_write32(cpu, %s, cpu->gpr[%d]);   /* stw r%d,%d(%s) */' % (ea, s, s, off, base))
        elif kind == 'stb':
            body.append('    mem_write8(cpu, %s, (u8)cpu->gpr[%d]);   /* stb r%d,%d(%s) */' % (ea, s, s, off, base))
        elif kind == 'sth':
            body.append('    mem_write16(cpu, %s, (u16)cpu->gpr[%d]);   /* sth r%d,%d(%s) */' % (ea, s, s, off, base))
        elif kind == 'stfs':
            body.append('    tls_stf32(cpu, %s, (f32)cpu->fpr[%d]);   /* stfs f%d,%d(%s) */' % (ea, s, s, off, base))
        else:
            body.append('    tls_stf64(cpu, %s, cpu->fpr[%d]);   /* stfd f%d,%d(%s) */' % (ea, s, s, off, base))
    elif kind in ('lwz', 'lbz', 'lfs', 'lfd', 'lha', 'lhz'):
        m = re.match(r'([rf])(\d+), ' + IMM + r'\((r\d+)\)$', ops)
        if not m: raise Refuse(ops)
        c, d, off, base = m.group(1), int(m.group(2)), int(m.group(3)), m.group(4)
        ea = ea_of(base, off)
        if kind in ('lfs', 'lfd'):
            pass   # 5c.46 AP-EO: the guard is emitted once, in emit(), for every FP mnemonic
        if kind == 'lwz':
            body.append('    cpu->gpr[%d] = mem_read32(cpu, %s);   /* lwz r%d,%d(%s) */' % (d, ea, d, off, base))
        elif kind == 'lbz':
            body.append('    cpu->gpr[%d] = mem_read8(cpu, %s);   /* lbz r%d,%d(%s) */' % (d, ea, d, off, base))
        elif kind == 'lhz':
            body.append('    cpu->gpr[%d] = mem_read16(cpu, %s);   /* lhz r%d,%d(%s) */' % (d, ea, d, off, base))
        elif kind == 'lha':
            body.append('    cpu->gpr[%d] = (u32)(s32)(s16)mem_read16(cpu, %s);   /* lha r%d,%d(%s) */' % (d, ea, d, off, base))
        elif kind == 'lfs':
            # 5c.46 AP-DM: `lfs` WRITES ps1 TOO, and the core's own model says so: `write_single_result`
            # (cpu.c) sets `fpr[d]` AND `ps1[d]` for every single-precision result, and the chunk's
            # `lfs` inlines exactly that —
            #     f64 value = dolrecomp_f32_from_bits(mem_read32(ctx, ea));
            #     ctx->fpr[d] = value;  ctx->ps1[d] = value;
            # `fmr`/`fneg`/`fabs` do NOT copy ps1 (each verified against the chunk), so this was the
            # only hand-rolled float form missing it. Found by the register comparison on
            # atn_Model_drawMeshNode: ps1[11] oracle 3FEC3C3C40000000 constant, body 0 or per-call
            # garbage, on 65 460 calls — invisible to the store comparison wherever the value is only
            # consumed by more `ps_*` math.
            body.append('    cpu->fpr[%d] = (f64)tls_ldf32(cpu, %s);   /* lfs f%d,%d(%s) */'
                        % (d, ea, d, off, base))
            body.append('    cpu->ps1[%d] = cpu->fpr[%d];   /* lfs writes the paired-single half too */'
                        % (d, d))
        else:
            body.append('    cpu->fpr[%d] = tls_ldf64(cpu, %s);   /* lfd f%d,%d(%s) */' % (d, ea, d, off, base))
    elif kind in ('lwzx', 'lbzx', 'lhzx', 'lhax', 'lfsx', 'lfdx',
                  'stwx', 'stbx', 'sthx', 'stfsx', 'stfdx'):
        m = re.match(r'([rf])(\d+), r(\d+), r(\d+)$', ops)
        if not m: raise Refuse(ops)
        c, r, a, b = m.group(1), int(m.group(2)), int(m.group(3)), int(m.group(4))
        if a == 0:
            ea = 'cpu->gpr[%d]' % b
        else:
            ea = 'cpu->gpr[%d] + cpu->gpr[%d]' % (a, b)
        if kind == 'lwzx' and c == 'r':
            C = 'cpu->gpr[%d] = mem_read32(cpu, %s)' % (r, ea)
        elif kind == 'lbzx' and c == 'r':
            C = 'cpu->gpr[%d] = mem_read8(cpu, %s)' % (r, ea)
        elif kind == 'lhzx' and c == 'r':
            C = 'cpu->gpr[%d] = mem_read16(cpu, %s)' % (r, ea)
        elif kind == 'lhax' and c == 'r':
            C = 'cpu->gpr[%d] = (u32)(s32)(s16)mem_read16(cpu, %s)' % (r, ea)
        elif kind == 'lfsx' and c == 'f':
            C = 'cpu->fpr[%d] = (f64)tls_ldf32(cpu, %s)' % (r, ea)
        elif kind == 'lfdx' and c == 'f':
            C = 'cpu->fpr[%d] = tls_ldf64(cpu, %s)' % (r, ea)
        elif kind == 'stwx' and c == 'r':
            C = 'mem_write32(cpu, %s, cpu->gpr[%d])' % (ea, r)
        elif kind == 'stbx' and c == 'r':
            C = 'mem_write8(cpu, %s, (u8)cpu->gpr[%d])' % (ea, r)
        elif kind == 'sthx' and c == 'r':
            C = 'mem_write16(cpu, %s, (u16)cpu->gpr[%d])' % (ea, r)
        elif kind == 'stfsx' and c == 'f':
            C = 'tls_stf32(cpu, %s, (f32)cpu->fpr[%d])' % (ea, r)
        elif kind == 'stfdx' and c == 'f':
            C = 'tls_stf64(cpu, %s, cpu->fpr[%d])' % (ea, r)
        else:
            raise Refuse(ops)
        if kind in ('lfsx', 'lfdx', 'stfsx', 'stfdx'):
            pass   # 5c.46 AP-EO: the guard is emitted once, in emit(), for every FP mnemonic
        body.append('    %s;   /* %s %s */' % (C, kind, ops))
        if kind == 'lfsx':
            # 5c.46 AP-DM: the INDEXED `lfs` writes ps1 as well, exactly like the D-form (the chunk's
            # `lfsx` inlines the same two assignments).
            body.append('    cpu->ps1[%d] = cpu->fpr[%d];   /* lfsx writes the paired-single half too */'
                        % (r, r))
    elif kind == 'rlwinm' or kind == 'rlwinm.':
        m = re.match(r'r(\d+), r(\d+), (\d+), (\d+), (\d+)$', ops)
        d, s, sh, mb, me = (int(x) for x in m.groups())
        # 5c.46 AP-DN: THE MASK WRAPS WHEN MB > ME, AND THE OLD FORMULA RENDERED IT AS EMPTY.
        #
        # `rlwinm rA,rS,SH,MB,ME` masks the field from MB through ME **wrapping through bit 31**,
        # so MB=31,ME=29 keeps every bit except 30. The old expression
        # ((0xFFFFFFFF >> mb) & (0xFFFFFFFF << (31 - me))) describes only the NON-wrapping case and
        # returns ZERO for MB=31,ME=29 - measured on the AP-DM batch's fn_8009D58C.c, whose body
        # rendered `rlwinm r26,r26,0,31,29` (the chunk: `& 0xFFFFFFFD`) as `& 0x00000000` at two
        # sites (0x8009D740, 0x8009D884). That zeroes the mesh-node FLAGS word (r26) in
        # atn_Model_drawMeshNode, which is why the three held rows moved frame 2 022: the command
        # struct's flags word was 0x00 instead of 0x10 and gx_beginQuadBatch took the other branch.
        # No accepted body contains an empty mask (checked: 0 of 1 250), so this cannot change the
        # accepted binary; the held batch must be RE-EMITTED with this fix and re-gated.
        if mb <= me:
            mask = (((1 << (me - mb + 1)) - 1) << (31 - me)) & 0xFFFFFFFF
        else:
            mask = (((1 << (32 - mb)) - 1) | (((1 << (me + 1)) - 1) << (31 - me))) & 0xFFFFFFFF
        if sh == 0:
            body.append('    cpu->gpr[%d] = cpu->gpr[%d] & 0x%08Xu;   /* %s r%d,r%d,0,%d,%d */'
                        % (d, s, mask, kind, d, s, mb, me))
        else:
            body.append('    cpu->gpr[%d] = tls_rotl32(cpu->gpr[%d], %d) & 0x%08Xu;   /* %s %s */'
                        % (d, s, sh, mask, kind, ops))
        # 5c.46 AP-DH: `rlwinm.` is a RECORD FORM - it sets CR0 from the result, and this game tests
        # flag bits with `rlwinm. rX, rY, S, 31, 31` followed by `bc`. Without the CR0 write a region
        # takes the wrong path in its own body, which the oracle sees immediately: measured on
        # 0x80013E14 in actor_validateIndex, the first row of the first region batch.
        if kind.endswith('.'):
            body += _cr0_lines('cpu->gpr[%d]' % d)
    elif kind in ('mflr', 'mtlr'):
        m = re.match(r'r(\d+)$', ops)
        r = int(m.group(1))
        if kind == 'mflr':
            body.append('    cpu->gpr[%d] = cpu->lr;   /* mflr r%d */' % (r, r))
        else:
            body.append('    cpu->lr = cpu->gpr[%d];   /* mtlr r%d */' % (r, r))
    elif kind == 'blr':
        # 5c.46 AP-DE: a RETURNING piece (the last piece of a split, 4 columns). The epilogue restored
        # the CALLER's lr from the frame with `mtlr rX`, which the table above already rendered into
        # cpu->lr - so the body returns that, NOT the callee's continuation that cpu->lr held when the
        # chassis dispatched this piece (AP-CQ's rule, spelled out in the manifest header).
        body.append('    return cpu->lr;   /* blr */')
    elif kind in ('stmw', 'lmw'):
        m = re.match(r'r(\d+), ' + IMM + r'\((r\d+)\)$', ops)
        d, off, base = int(m.group(1)), int(m.group(2)), m.group(3)
        ea = ea_of(base, off)
        if kind == 'stmw':
            body.append('    { u32 ea = %s; for (u32 k = %du; k < 32u; k++) mem_write32(cpu,'
                        ' ea + 4u * (k - %du), cpu->gpr[k]); }   /* stmw %s */'
                        % (ea, d, d, ops))
        else:
            body.append('    { u32 ea = %s; for (u32 k = %du; k < 32u; k++) cpu->gpr[k] ='
                        ' mem_read32(cpu, ea + 4u * (k - %du)); }   /* lmw %s */'
                        % (ea, d, d, ops))
    elif kind in ('psq_l', 'psq_st', 'psq_lx', 'psq_stx', 'psq_lu', 'psq_stu', 'psq_lux'):
        # 5c.46 AP-CG: the UPDATE forms (`psq_lu`/`psq_stu`/`psq_lux`) are the same access plus
        # `rA = EA`, and the chunk renders them exactly like the byte update forms with ONE exception:
        # it guards the update with `if (ctx->exception) return;` after the access, because a faulting
        # paired load/store must NOT update rA. The body keeps that guard as `if (ok)`, so a fault
        # leaves rA alone (the register comparison covers rA, so this is the one thing a body cannot
        # afford to get wrong here). `psq_stux` does not occur in this binary.
        if kind.endswith('x'):
            m = re.match(r'f(\d+), r(\d+), r(\d+), (\d+), (\d+)$', ops)
            if not m: raise Refuse(ops)
            fr, a, b, w, gqr = (int(x) for x in m.groups())
            if a == 0 and kind.endswith('ux'):
                raise Refuse('%s with rA = 0' % kind)   # reserved by the ISA: no update register
            ea = 'cpu->gpr[%d]' % b if a == 0 else 'cpu->gpr[%d] + cpu->gpr[%d]' % (a, b)
            indexed = 'true'
            # 5c.46 AP-EV: AN INDEXED psq FORM IS NOT AN UPDATE FORM. This read `upd = a` for every
            # `*x` kind, so `psq_lx` (180 sites in this binary) and `psq_stx` (176) - the two
            # NON-updating indexed forms - wrote `rA = EA`. The chunk does not: `psq_lx f31, r1, r0, 0, 0`
            # renders as `ea = gpr[1] + gpr[0]; ppc_psq_load_inline(...)` with no `gpr[1] = ea`, and the
            # ISA's update forms are `psq_lu`/`psq_stu` (D-form, 217/161 sites, handled below) and
            # `psq_lux` (X-form, 5 sites, `ux`). Nothing caught it until `fn_8022DD1C`'s re-emit because
            # every body emitted since AP-CG happened to contain only the D-form: the first file with a
            # psq_stx/psq_lx site was this one, and the 900-frame `native_regs.ps1` filter named it as
            # `0x8022F9D4 ... first=gpr1` on 1 call - the frame pointer walked up 3912, 3896, 3880, ...
            # instead of staying put. The update is `ux` only.
            upd = a if kind.endswith('ux') else None
        else:
            m = re.match(r'f(\d+), ' + IMM + r'\((r\d+)\), (\d+), (\d+)$', ops)
            if not m: raise Refuse(ops)
            fr, off, base, w, gqr = int(m.group(1)), int(m.group(2)), m.group(3), int(m.group(4)), int(m.group(5))
            if base == 'r0' and kind.endswith('u'):
                raise Refuse('%s with rA = 0' % kind)
            ea, indexed = ea_of(base, off), 'false'
            upd = reg(base) if kind.endswith('u') else None
        # The core helpers the generated chunk calls, so the body's paired-single access IS the
        # reference's: type-0 store flushes a denormal to +0 exactly as ppc_psq_store does.
        fn = 'ppc_psq_load_inline' if kind.startswith('psq_l') else 'ppc_psq_store_inline'
        if upd is not None:
            body.append('    { u32 ea = %s; bool ok = %s(cpu, %du, ea, %s, %du, %s, 0x%su);'
                        % (ea, fn, fr, 'true' if w else 'false', gqr, indexed, pc))
            body.append('      if (ok) cpu->gpr[%d] = ea; }   /* %s %s */' % (upd, kind, ops))
        else:
            body.append('    %s(cpu, %du, %s, %s, %du, %s, 0x%su);   /* %s %s */'
                        % (fn, fr, ea, 'true' if w else 'false', gqr, indexed, pc, kind, ops))
    elif kind in ('ps_add', 'ps_sub', 'ps_mul', 'ps_div'):
        # 5c.46 AP-CG: THE PAIRED-SINGLE ARITHMETIC FAMILY, and the point is that the body does not
        # implement it - it calls THE SAME `ppc_ps_*_op` helper the recompiled chunk calls, so denormal
        # flush, the FPCC field and both halves of the pair cannot disagree with the reference. The
        # chunk's text, copied verbatim (`// 8009C080: ps_mul f2, f2, f4` ->
        # `ppc_ps_mul_op(ctx, 2, 2, 4)`), and the same four helpers cover add/sub/mul/div.
        m = re.match(r'f(\d+), f(\d+), f(\d+)$', ops)
        if not m:
            raise Refuse(ops)
        d, a, c = (int(x) for x in m.groups())
        body.append('    ppc_ps_%s_op(cpu, %du, %du, %du);   /* %s %s */'
                    % (kind[3:], d, a, c, kind, ops))
    elif kind in ('ps_muls0', 'ps_muls1'):
        # `ppc_ps_muls0(ctx, 2, 2, 0)` for `ps_muls0 f2, f2, f0`: the SCALAR is ps0 (muls0) or ps1
        # (muls1) of the third operand, and the helper reads the pair exactly as the chunk does.
        m = re.match(r'f(\d+), f(\d+), f(\d+)$', ops)
        if not m:
            raise Refuse(ops)
        d, a, c = (int(x) for x in m.groups())
        body.append('    ppc_%s(cpu, %du, %du, %du);   /* %s %s */' % (kind, d, a, c, kind, ops))
    elif kind in ('ps_madd', 'ps_msub', 'ps_nmadd', 'ps_nmsub'):
        # The chunk's form is `ppc_ps_madd_op(ctx, D, A, C, B, subtract, negative)`: `ps_madd` is
        # (false, false), `ps_msub` (true, false), `ps_nmadd` (false, true), `ps_nmsub` (true, true) -
        # all four verified against the chunk's own call at a real site.
        m = re.match(r'f(\d+), f(\d+), f(\d+), f(\d+)$', ops)
        if not m:
            raise Refuse(ops)
        d, a, c, b = (int(x) for x in m.groups())
        subtract = kind in ('ps_msub', 'ps_nmsub')
        negative = kind in ('ps_nmadd', 'ps_nmsub')
        body.append('    ppc_ps_madd_op(cpu, %du, %du, %du, %du, %s, %s);   /* %s %s */'
                    % (d, a, c, b, 'true' if subtract else 'false',
                       'true' if negative else 'false', kind, ops))
    elif kind in ('ps_madds0', 'ps_madds1'):
        m = re.match(r'f(\d+), f(\d+), f(\d+), f(\d+)$', ops)
        if not m:
            raise Refuse(ops)
        d, a, c, b = (int(x) for x in m.groups())
        body.append('    ppc_%s(cpu, %du, %du, %du, %du);   /* %s %s */' % (kind, d, a, c, b, kind, ops))
    elif kind in ('ps_sum0', 'ps_sum1'):
        m = re.match(r'f(\d+), f(\d+), f(\d+), f(\d+)$', ops)
        if not m:
            raise Refuse(ops)
        d, a, c, b = (int(x) for x in m.groups())
        body.append('    ppc_%s(cpu, %du, %du, %du, %du);   /* %s %s */' % (kind, d, a, c, b, kind, ops))
    elif kind in ('ps_res', 'ps_rsqrte'):
        m = re.match(r'f(\d+), f(\d+)$', ops)
        if not m:
            raise Refuse(ops)
        d, b = (int(x) for x in m.groups())
        body.append('    ppc_%s_op(cpu, %du, %du);   /* %s %s */' % (kind, d, b, kind, ops))
    elif kind in ('ps_merge00', 'ps_merge01', 'ps_merge10', 'ps_merge11'):
        # ps_mergeXY fD, fA, fB: the first half comes from psX of A, the second from psY of B, where
        # ps0 is `fpr[]` and ps1 is `ps1[]`. The chunk inlines it as two assignments; copied here
        # (merge00 f9,f11,f11 -> fpr[9]=fpr[11], ps1[9]=fpr[11]; merge10 f8,f4,f12 ->
        # fpr[8]=ps1[4], ps1[8]=fpr[12]).
        m = re.match(r'f(\d+), f(\d+), f(\d+)$', ops)
        if not m:
            raise Refuse(ops)
        d, a, b = (int(x) for x in m.groups())
        h0 = 'cpu->ps1[%d]' % a if kind in ('ps_merge10', 'ps_merge11') else 'cpu->fpr[%d]' % a
        h1 = 'cpu->ps1[%d]' % b if kind in ('ps_merge01', 'ps_merge11') else 'cpu->fpr[%d]' % b
        body.append('    { f64 ps0 = %s; f64 ps1 = %s; cpu->fpr[%d] = ps0; cpu->ps1[%d] = ps1; }'
                    '   /* %s %s */' % (h0, h1, d, d, kind, ops))
    elif kind == 'ps_mr':
        m = re.match(r'f(\d+), f(\d+)$', ops)
        if not m:
            raise Refuse(ops)
        d, b = (int(x) for x in m.groups())
        body.append('    { cpu->fpr[%d] = cpu->fpr[%d]; cpu->ps1[%d] = cpu->ps1[%d]; }   /* ps_mr %s */'
                    % (d, b, d, b, ops))
    elif kind == 'ps_sel':
        # `ps_sel fD, fA, fC, fB`: psX of A is the selector, fpr[] for ps0 and ps1[] for ps1 - the
        # chunk compares the SINGLE (`(f32)ctx->fpr[4] >= 0.0f`), which a double comparison would get
        # wrong for a value that rounds across zero.
        m = re.match(r'f(\d+), f(\d+), f(\d+), f(\d+)$', ops)
        if not m:
            raise Refuse(ops)
        d, a, c, b = (int(x) for x in m.groups())
        body.append('    { cpu->fpr[%d] = ((f32)cpu->fpr[%d] >= 0.0f) ? cpu->fpr[%d] : cpu->fpr[%d];'
                    % (d, a, c, b))
        body.append('      cpu->ps1[%d] = ((f32)cpu->ps1[%d] >= 0.0f) ? cpu->ps1[%d] : cpu->ps1[%d]; }'
                    '   /* ps_sel %s */' % (d, a, c, b, ops))
    elif kind in ('ps_cmpu0', 'ps_cmpu1', 'ps_cmpo0', 'ps_cmpo1'):
        # The chunk renders every one of the four as `ppc_fcmp(ctx, crfd, fpr[a], fpr[b], ordered)` -
        # ps_cmpo0 -> (…, true) at `// 800B43DC`, so the ordered flag is the only difference between
        # the four and ps_cmpx1 compares the same fpr[] halves as ps_cmpx0.
        m = re.match(r'cr(\d+), f(\d+), f(\d+)$', ops)
        if not m:
            raise Refuse(ops)
        cr, a, b = (int(x) for x in m.groups())
        ordered = 'true' if kind.startswith('ps_cmpo') else 'false'
        body.append('    ppc_fcmp(cpu, %du, cpu->fpr[%d], cpu->fpr[%d], %s);   /* %s %s */'
                    % (cr, a, b, ordered, kind, ops))
    elif kind in ('ps_neg', 'ps_abs', 'ps_nabs'):
        # 5c.46 AP-EI: THE PAIRED-SINGLE SIGN FORMS. These were the board's reachable top (`ps_neg` in
        # math_normalizeAngle 0.073 % and PSVECCrossProduct 0.018 %) and they are NOT a `ppc_ps_*` core
        # helper: the chunk inlines a bit operation on BOTH halves of the pair, on the SINGLE-precision
        # representation of each (`dolrecomp_ps_to_bits` IS `dolrecomp_f32_to_bits`), behind the FP
        # guard that AP-EE proved is an MSR[FP] write:
        #     if (!ppc_fp_available_inline(ctx, <pc>)) return;
        #     ctx->fpr[D] = dolrecomp_ps_from_bits(dolrecomp_ps_to_bits(ctx->fpr[D]) ^ 0x80000000u);
        #     ctx->ps1[D] = dolrecomp_ps_from_bits(dolrecomp_ps_to_bits(ctx->ps1[D]) ^ 0x80000000u);
        # The conversion is copied from the chunk (`tls_ps_to_bits`/`tls_ps_from_bits`, prelude) rather
        # than spelled `(f32)x`, because the chunk's f32 conversion TRUNCATES toward zero and flushes
        # denormals - a C cast rounds to nearest, so a value that reached `fpr` through an `lfd` would
        # round differently and the register file would be the one to say so.
        m = re.match(r'f(\d+), f(\d+)$', ops)
        if not m:
            raise Refuse(ops)
        d, b = int(m.group(1)), int(m.group(2))
        op = {'ps_neg': '^ 0x80000000u', 'ps_abs': '& 0x7FFFFFFFu',
              'ps_nabs': '| 0x80000000u'}[kind]
        body.append('    cpu->fpr[%d] = tls_ps_from_bits(tls_ps_to_bits(cpu->fpr[%d]) %s);   /* %s %s */'
                    % (d, b, op, kind, ops))
        body.append('    cpu->ps1[%d] = tls_ps_from_bits(tls_ps_to_bits(cpu->ps1[%d]) %s);'
                    '   /* %s writes the paired-single half too */' % (d, b, op, kind))
    elif kind in ('fadds', 'fsubs', 'fmuls', 'fdivs', 'fadd', 'fsub', 'fmul', 'fdiv'):
        m = re.match(r'f(\d+), f(\d+), f(\d+)$', ops)
        d, a, b = (int(x) for x in m.groups())
        body.append('    ppc_%s(cpu, %du, %du, %du);   /* %s %s */' % (kind, d, a, b, kind, ops))
    elif kind in ('fmr', 'fneg', 'fabs'):
        m = re.match(r'f(\d+), f(\d+)$', ops)
        d, a = int(m.group(1)), int(m.group(2))
        if kind == 'fmr':
            C = 'cpu->fpr[%d]' % a
        elif kind == 'fneg':
            # The chunk's own form: flip the double's sign BIT, so -0.0 and a NaN sign are exact.
            C = 'tls_f64_from_bits(tls_f64_bits(cpu->fpr[%d]) ^ 0x8000000000000000ull)' % a
        else:
            C = 'tls_f64_from_bits(tls_f64_bits(cpu->fpr[%d]) & 0x7FFFFFFFFFFFFFFFull)' % a
        body.append('    cpu->fpr[%d] = %s;   /* %s %s */' % (d, C, kind, ops))
    elif kind in ('fmadds', 'fmsubs', 'fnmadds', 'fnmsubs', 'fmadd', 'fmsub', 'fnmadd', 'fnmsub'):
        # 5c.46 AP-CG: `fnmsubs` was never in this tuple - it was listed as a SECOND `'fnmsub'`, so the
        # single-precision negative form fell through to "unknown instruction" and refused `PSVECMag`
        # (0.171 %). The chunk's own rendering of `fnmsubs f1,f1,f2,f0` is
        # `ppc_fma(ctx, fpr[1], fpr[2], fpr[0], true, true, true, &fpr[1] = ...)`, which is exactly what
        # the flags below compute for this name, so the fix is the name and nothing else.
        m = re.match(r'f(\d+), f(\d+), f(\d+), f(\d+)$', ops)
        d, a, c, b = (int(x) for x in m.groups())
        single = kind.endswith('s')
        subtract = kind.startswith(('fmsub', 'fnmsub'))
        negative = kind.startswith('fn')
        # ppc_fma takes (a, c, b) with the expression a*c + b; the chunk then writes the result to
        # BOTH halves of the pair for a single-precision op (write_single_result does the same for
        # the ppc_fadds family), so ps1[d] is written here exactly as the reference writes it.
        if single:
            body.append('    { f64 r; if (ppc_fma(cpu, cpu->fpr[%d], cpu->fpr[%d], cpu->fpr[%d],'
                        ' true, %s, %s, &r)) cpu->fpr[%d] = cpu->ps1[%d] = r; }   /* %s %s */'
                        % (a, c, b, 'true' if subtract else 'false',
                           'true' if negative else 'false', d, d, kind, ops))
        else:
            body.append('    { f64 r; if (ppc_fma(cpu, cpu->fpr[%d], cpu->fpr[%d], cpu->fpr[%d],'
                        ' false, %s, %s, &r)) cpu->fpr[%d] = r; }   /* %s %s */'
                        % (a, c, b, 'true' if subtract else 'false',
                           'true' if negative else 'false', d, kind, ops))
    elif kind == 'frsp':
        m = re.match(r'f(\d+), f(\d+)$', ops)
        d, a = int(m.group(1)), int(m.group(2))
        body.append('    ppc_frsp(cpu, %du, %du);   /* frsp %s */' % (d, a, ops))
    elif kind in ('fcmpu', 'fcmpo'):
        m = re.match(r'cr(\d+), f(\d+), f(\d+)$', ops)
        if not m: raise Refuse(ops)
        cr, a, b = int(m.group(1)), int(m.group(2)), int(m.group(3))
        body.append('    ppc_fcmp(cpu, %du, cpu->fpr[%d], cpu->fpr[%d], %s);   /* %s %s */'
                    % (cr, a, b, 'false' if kind == 'fcmpu' else 'true', kind, ops))
    elif kind in ('fres', 'frsqrte'):
        m = re.match(r'f(\d+), f(\d+)$', ops)
        d, a = int(m.group(1)), int(m.group(2))
        # fres is a SINGLE-precision estimate, so the chunk writes both halves of the pair; frsqrte
        # is a double op and writes only fpr[d]. Reproduced as the reference emits it.
        if kind == 'fres':
            body.append('    { f64 r; if (ppc_fres(cpu, cpu->fpr[%d], &r)) cpu->fpr[%d] ='
                        ' cpu->ps1[%d] = r; }   /* fres %s */' % (a, d, d, ops))
        else:
            body.append('    { f64 r; if (ppc_frsqrte(cpu, cpu->fpr[%d], &r)) cpu->fpr[%d] = r; }'
                        '   /* frsqrte %s */' % (a, d, ops))
    elif kind == 'fctiwz':
        m = re.match(r'f(\d+), f(\d+)$', ops)
        d, a = int(m.group(1)), int(m.group(2))
        body.append('    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[%d], true, &r)) cpu->fpr[%d] ='
                    ' tls_f64_from_bits(r); }   /* fctiwz %s */' % (a, d, ops))
    elif kind == 'cntlzw':
        m = re.match(r'r(\d+), r(\d+)$', ops)
        d, a = int(m.group(1)), int(m.group(2))
        body.append('    cpu->gpr[%d] = cpu->gpr[%d] ? (u32)__builtin_clz(cpu->gpr[%d]) : 32u;'
                    '   /* cntlzw %s */' % (d, a, a, ops))
    elif kind in ('extsb', 'extsh'):
        m = re.match(r'r(\d+), r(\d+)$', ops)
        d, a = int(m.group(1)), int(m.group(2))
        C = '(u32)(s32)(s8)cpu->gpr[%d]' % a if kind == 'extsb' else '(u32)(s32)(s16)cpu->gpr[%d]' % a
        body.append('    cpu->gpr[%d] = %s;   /* %s %s */' % (d, C, kind, ops))
    elif kind == 'bl':
        m = re.match(r'0x([0-9A-F]{8})$', ops)
        tgt = m.group(1)
        if region is not None:
            # 5c.46 AP-DH: inside a region every call site decides its own exit. An in-chunk `bl`
            # was `ctx->lr = <pc+4>; goto label_<callee>` in the original, so the body runs it
            # in-block and continues; a cross-chunk one was a hand-over and stays one, with the
            # continuation being this instruction's own address + 4 - never a value typed twice.
            r_aset, r_boundary, r_base, r_yield, r_conts, r_edge, r_selfdc = region
            # 5c.46 AP-DM: THE THIRD SHAPE - THE CALLEE CANNOT RETURN, SO THE REGION FOLLOWED IT.
            # The chunk's text is `ctx->lr = <site+4>; [if (downcount <= -BUDGET) { pc = <callee>;
            # return; }] goto label_<callee>;` and the planner has put the callee's code IN this
            # region (`tgt` is a member), because no path of the callee returns: its own execution
            # leaves the chunk. So the body does exactly what the chunk does - set lr, keep the
            # pre-call test where the chunk has one, and jump into the inlined code. No call, no
            # continuation: the callee never comes back, so `<site+4>` is not a successor of this
            # path and the row must not name it.
            if int(tgt, 16) in r_aset and tgt not in ibset:
                body.append('    cpu->lr = 0x%08Xu;   /* the chunk\'s bl: the callee is BEHIND the '
                            'site */' % (int(pc, 16) + 4)
                            if r_yield.get(int(pc, 16)) is not None else
                            '    cpu->lr = 0x%08Xu;   /* the chunk\'s bl */' % (int(pc, 16) + 4))
                if r_yield.get(int(pc, 16)) is not None:
                    body.append('    if (cpu->downcount <= tls_oracle_chain_threshold())')
                    body.append('        return 0x%su;   /* the chunk suspends AT the call (the '
                                'callee is BEHIND the site) */' % tgt)
                body.append('    goto label_%s;   /* INLINED: the callee cannot return, so its code '
                            'is in this region */' % tgt)
                return
            if tgt in ibset:
                if r_yield or r_selfdc:
                    # 5c.46 AP-DI: a YIELDING region pays the chunk's decrementer costs itself, so the
                    # in-block call's own cycles must be paid too - `tls_native_guest_call` is cycle
                    # neutral (its restore is what makes every non-yielding row's `dcyc` exact), and
                    # leaving the callee's cycles out would delay the hand-over past the original's.
                    #
                    # 5c.46 AP-EB: A `SELFDC` PIECE IS THE SAME FORM WITHOUT A BACK EDGE. Its reason is
                    # the callee itself: every path of it LEAVES the chunk (that is what made the
                    # planner call the piece `blocked`), so the ORIGINAL's dispatch ends wherever the
                    # callee's own first dispatch ended - a cross-chunk call target or an indirect
                    # target the body cannot name. Running the callee to completion would keep
                    # executing where the original had already handed the chassis a pc, and the
                    # charge would have to absorb the whole excursion. So the body runs ONE dispatch
                    # and hands the pc over; the row is one dispatch, pays its own costs, and the
                    # probe stops the oracle at the same place.
                    #
                    # 5c.46 AP-DJ: AND THE CALL IS A SUSPENSION POINT. The chunk's own shape is
                    #     ctx->lr = <cont>;
                    #     if (ctx->downcount <= -BUDGET) { ctx->pc = <callee>; return; }
                    #     goto label_<callee>;
                    # so the original's enclosing dispatch ends at the callee - at the call itself,
                    # and at the callee's own back-edge suspensions. `tls_native_guest_call_yield`
                    # runs ONE dispatch and reports where it ended; a non-zero pc is the row's
                    # hand-over. Measured: row 0x802371BC, ONE dispatch in 24 441, where running the
                    # callee to completion cost one 59-cycle block the original never spent while the
                    # pc, the lr and every compared byte agreed.
                    #
                    # 5c.46 AP-DL: BUT THE PRE-CALL TEST EXISTS ONLY FOR A BACKWARD CALLEE
                    # (`emit_direct_branch`: `if (local_backward)`), and THE RETURN IS A HAND-OVER AT
                    # EVERY SITE, forward or backward, because the callee's `blr` routes through
                    # `return_dispatch_<chunk>`:
                    #     ctx->pc = ctx->lr & ~3;                       <- the continuation
                    #     if (downcount <= -BUDGET) return;             <- THE DISPATCH ENDS HERE
                    #     switch (pc) { case <cont>: goto label_<cont>; ... }
                    # A body that always resumed in C would keep executing where the original handed
                    # the chassis a pc - measured on 0x8046E890, whose forward call cost MISMATCH-PC
                    # (native=callee, oracle=continuation), MISMATCH-DC (+39) and two stores the
                    # original made and the body did not. So the two halves are emitted separately,
                    # each behind the test the chunk has at that point and no other.
                    cont = r_conts.get(int(pc, 16), int(pc, 16) + 4)
                    if cont != int(pc, 16) + 4:
                        raise Refuse('plan says the continuation of 0x%s is 0x%08X' % (pc, cont))
                    body.append('    cpu->lr = 0x%08Xu;   /* the chunk\'s bl sets lr before it can '
                                'suspend */' % cont)
                    if r_yield.get(int(pc, 16)) is not None:
                        body.append('    if (cpu->downcount <= tls_oracle_chain_threshold())')
                        body.append('        return 0x%su;   /* the chunk suspends AT the in-chunk call '
                                    '(the callee is BEHIND the site) */' % tgt)
                    body.append('    { s64 tls_cyc = 0;')
                    body.append('      u32 tls_y = tls_native_guest_call_yield(cpu, 0x%su, &tls_cyc);'
                                '   /* in-block call %s */' % (tgt, ops))
                    body.append('      cpu->downcount -= tls_cyc;')
                    body.append('      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its '
                                'chunk: hand the pc it ended at over */ }')
                    body.append('    if (tls_native_call_continuation(cpu, 0x%08Xu))' % cont)
                    body.append('        return 0x%08Xu;   /* the callee RETURNED and the chunk\'s '
                                'return_dispatch test ends the dispatch at the continuation */' % cont)
                    return
                body.append('    tls_native_guest_call(cpu, 0x%su);   /* in-block call %s */'
                            % (tgt, ops))
                return
            if r_base <= int(tgt, 16) < r_boundary:
                raise Refuse('in-chunk call 0x%s is neither in-block nor inlined by the plan' % tgt)
            body.append('    cpu->lr = 0x%08Xu;   /* continuation of the call at %s */'
                        % (int(pc, 16) + 4, pc))
            body.append('    return 0x%su;' % tgt)
            return
        if tgt in ibset and not last:
            # 5c.46 AP-DD: an in-chunk `bl` INSIDE a piece. The original chunk did
            # `ctx->lr = <cont>; goto label_<tgt>;`, so the callee ran inside this block and the
            # chassis never dispatched it; the piece runs it now, in its own block, and continues
            # with the next instruction (AP-CR's rule, one level below a whole-function body).
            # `--check-rows` audits exactly this: it fails a row whose body is missing one.
            body.append('    tls_native_guest_call(cpu, 0x%su);   /* in-block call %s */'
                        % (tgt, ops))
            return
        callee.append(tgt)
        body.append('    cpu->lr = 0x%su;' % cont)
        body.append('    return 0x%su;' % callee[-1])
    elif kind in CMP_MNEMS:
        # cmpwi rA, imm / cmpw rA, rB / cmplw rA, rB / cmplwi rA, imm, with an optional `crN` first
        # operand. The chunk's shape (any chunk file): cr_bits in bits 28..31 of ctx->cr for CR0,
        # shifted by 4 for each field; unsigned for the `l` forms.
        parts = [x.strip() for x in ops.split(',')]
        crf = 0
        if parts[0].startswith('cr'):
            crf = int(parts[0][2:])
            parts = parts[1:]
        unsigned = kind.startswith('cmpl')
        if len(parts) == 2:
            ra, second = parts
            if second.startswith('r'):
                ea_expr = ('cpu->gpr[%d]' % int(second[1:]), 'cpu->gpr[%d]' % int(ra[1:]))
            else:
                ea_expr = ('%du' % (int(second, 0) & 0xFFFFFFFF), 'cpu->gpr[%d]' % int(ra[1:]))
        elif len(parts) == 3:      # the explicit-zero form `cmpwi rA, 0, imm`
            ra, mid, second = parts
            ea_expr = ('%du' % (int(second, 0) & 0xFFFFFFFF), 'cpu->gpr[%d]' % int(ra[1:]))
        else:
            raise Refuse(ops)
        b_expr, a_expr = ea_expr
        cast = 'u32' if unsigned else 's32'
        shift = 28 - 4 * crf
        body.append('    { %s val_a = (%s)(%s); %s val_b = (%s)(%s); u32 cr_bits = 0;'
                    % (cast, cast, a_expr, cast, cast, b_expr))
        body.append('      if (val_a < val_b)  cr_bits |= 0x8u;')
        body.append('      if (val_a > val_b)  cr_bits |= 0x4u;')
        body.append('      if (val_a == val_b) cr_bits |= 0x2u;')
        body.append('      cr_bits |= (cpu->xer >> 31) & 1u;')
        body.append('      cpu->cr = (cpu->cr & 0x%08Xu) | (cr_bits << %du); }   /* %s %s */'
                    % ((~(0xF << shift)) & 0xFFFFFFFF, shift, kind, ops))
    elif kind in CR_MNEMS:
        # cror/crxor/... crbD, crbA, crbB - one CR bit each, BI = 4*field+bit. The chunk's shape:
        # `a = (cr >> (31-BI_A)) & 1; ... cr = (cr & ~mask) | (value ? mask : 0)`.
        m = re.match(r'(\d+), (\d+), (\d+)$', ops)
        if not m:
            raise Refuse(ops)
        d, a, b = (int(x) for x in m.groups())
        op = {'cror': '|', 'crorc': '|', 'crxor': '^', 'crand': '&', 'crandc': '&',
              'creqv': '==', 'crnand': '&', 'crnor': '|'}[kind]
        if kind in ('crorc', 'crnand', 'crnor', 'crandc'):
            raise Refuse('%s (not emitted by this code yet)' % kind)
        body.append('    { u32 a = (cpu->cr >> (31u - %du)) & 1u;' % a)
        body.append('      u32 b = (cpu->cr >> (31u - %du)) & 1u;' % b)
        body.append('      u32 mask = 0x%08Xu;' % (0x80000000 >> d))
        if kind == 'creqv':
            body.append('      u32 value = (a == b) & 1u;')
        else:
            body.append('      u32 value = (a %s b) & 1u;' % op)
        body.append('      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* %s %s */'
                    % (kind, ops))
    elif kind == 'mtctr':
        m = re.match(r'r(\d+)$', ops)
        if not m:
            raise Refuse(ops)
        body.append('    cpu->ctr = cpu->gpr[%d];   /* mtctr %s */' % (int(m.group(1)), ops))
    elif re.match(r'^m[tf]gqr[0-7]$', kind):
        # The chunk's GQR model is a plain array (`ctx->gqr[6] = ctx->gpr[4];`), and the psq helpers
        # take the REGISTER INDEX and read it, so a dynamically built GQR (atn_Curve_evaluate packs a
        # type/scale into r0 and stores it in GQR6) needs nothing but this assignment.
        m = re.match(r'r(\d+)$', ops)
        if not m:
            raise Refuse(ops)
        n, r = int(kind[-1]), int(m.group(1))
        if kind.startswith('mt'):
            body.append('    cpu->gqr[%d] = cpu->gpr[%d];   /* %s */' % (n, r, kind))
        else:
            body.append('    cpu->gpr[%d] = cpu->gqr[%d];   /* %s */' % (r, n, kind))
    elif kind.rstrip('.') in ('subfic', 'subfc', 'subfe', 'addc', 'adde', 'subfze'):
        # 5c.46 AP-EQ: THE CARRY FAMILY IS ONE ARM, NOT THREE MNEMONICS PLUS A REFUSAL LIST.
        # The chunk's shapes, copied from `build/recomp/generated/chunks`:
        #   addc   rD,rA,rB : wide = gpr[A] + gpr[B]                       (no carry in)
        #   adde   rD,rA,rB : wide = gpr[A] + gpr[B] + CA
        #   subfc  rD,rA,rB : wide = gpr[B] + ~gpr[A] + 1
        #   subfe  rD,rA,rB : wide = ~gpr[A] + gpr[B] + CA
        #   subfze rD,rA    : wide = ~gpr[A] + CA                          (no rB: `subfze r29,r29`)
        #   subfic rD,rA,IMM: wide = IMM + ~gpr[A] + 1
        # each storing the result into gpr[D] and the CARRY OUT into xer bit 29 - which is the bit a
        # following `addze`/`subfe`/`adde` READS, so a body that drops it silently breaks the next
        # multi-word add in the same block. `addc` (127 sites in the chunk) and `adde` (177) were
        # simply absent from the table: `gx_beginQuadBatch` (0.995 %) refused its last three pieces on
        # `adde` alone, and `subfze` (15 sites) was absent too. The record forms (`adde.` 6 sites,
        # `subfe.` 4) set CR0 as well, so the dot is stripped to select the operation and the chunk's
        # CR0 sentence is appended once, after the base form - the same shape AP-ED gave the ALU row.
        rec = kind.endswith('.')
        base = kind.rstrip('.')
        if base == 'subfic':
            m = re.match(r'r(\d+), r(\d+), ' + IMM + '$', ops)
            if not m: raise Refuse(ops)
            d, a, v = int(m.group(1)), int(m.group(2)), int(m.group(3))
            body.append('    { u64 res = (u64)(u32)%du + (u64)(~cpu->gpr[%d]) + 1u;'
                        % (v & 0xFFFFFFFF, a))
            body.append('      cpu->gpr[%d] = (u32)res;' % d)
        elif base == 'subfze':
            m = re.match(r'r(\d+), r(\d+)$', ops)
            if not m: raise Refuse(ops)
            d, a = int(m.group(1)), int(m.group(2))
            body.append('    { u32 a = ~cpu->gpr[%d];' % a)
            body.append('      u32 carry = (cpu->xer >> 29) & 1u;')
            body.append('      u64 wide = (u64)a + carry;')
            body.append('      cpu->gpr[%d] = (u32)wide;' % d)
        else:
            m = re.match(r'r(\d+), r(\d+), r(\d+)$', ops)
            if not m: raise Refuse(ops)
            d, a, b = (int(x) for x in m.groups())
            if base in ('addc', 'adde'):
                body.append('    { u32 a = cpu->gpr[%d]; u32 b = cpu->gpr[%d];' % (a, b))
            else:
                body.append('    { u32 a = ~cpu->gpr[%d]; u32 b = cpu->gpr[%d];' % (a, b))
            if base == 'addc':
                body.append('      u64 wide = (u64)a + (u64)b;')
            elif base == 'subfc':
                body.append('      u64 wide = (u64)b + (u64)a + 1u;')
            else:                       # adde, subfe
                body.append('      u32 carry = (cpu->xer >> 29) & 1u;')
                body.append('      u64 wide = (u64)a + (u64)b + carry;')
            body.append('      cpu->gpr[%d] = (u32)wide;' % d)
        # 5c.46 AP-DM: THE CA SENTENCE NAMES THE WIDE VARIABLE THE BRANCH ABOVE DECLARED. `subfic`
        # declares `res`, every other form declares `wide` - and this line said `res` for all of them,
        # so every `subfc`/`subfe` body failed to compile. Nothing had emitted one until that batch
        # (fn_800A0A68), which is why the table's own defect survived: the emitter is only as tested
        # as the instructions the queue's rows actually contain.
        body.append('      cpu->xer = (cpu->xer & ~0x20000000u) | '
                    '(((u32)(%s >> 32) & 1u) << 29); }   /* %s %s */'
                    % ('res' if base == 'subfic' else 'wide', kind, ops))
        if rec:
            body.extend(_cr0_lines('cpu->gpr[%d]' % d))
    elif kind == 'addze':
        m = re.match(r'r(\d+), r(\d+)$', ops)
        d, a = int(m.group(1)), int(m.group(2))
        body.append('    { u32 a = cpu->gpr[%d];' % a)
        body.append('      u64 wide = (u64)a + ((cpu->xer >> 29) & 1u);')
        body.append('      u32 res = (u32)wide;')
        body.append('      cpu->gpr[%d] = res;' % d)
        body.append('      cpu->xer = (cpu->xer & ~0x20000000u) | '
                    '(((u32)(wide >> 32) & 1u) << 29); }   /* addze %s */' % ops)
    elif kind in ('rlwimi', 'rlwimi.'):
        m = re.match(r'r(\d+), r(\d+), (\d+), (\d+), (\d+)$', ops)
        if not m:
            raise Refuse(ops)
        d, s, sh, mb, me = (int(x) for x in m.groups())
        mask = ((0xFFFFFFFF >> mb) & (0xFFFFFFFF << (31 - me))) & 0xFFFFFFFF
        body.append('    { u32 rot = tls_rotl32(cpu->gpr[%d], %du);' % (s, sh))
        body.append('      cpu->gpr[%d] = (cpu->gpr[%d] & 0x%08Xu) | (rot & 0x%08Xu); }'
                    '   /* %s %s */' % (d, d, (~mask) & 0xFFFFFFFF, mask, kind, ops))
        if kind.endswith('.'):
            body += _cr0_lines('cpu->gpr[%d]' % d)
    elif kind in ('lwzu', 'lbzu', 'lhzu', 'lfsu', 'lfdu', 'lfsux', 'lfdux',
                   'lwzux', 'lbzux', 'lhzux'):
        # 5c.46 AP-CF: `lbzu` is `lwzu`'s byte form and was the ONE refusal on `memcmp` (0.594 % of
        # sampled dispatches) and `CXUncompressLZ` (2.839 %). The chunk's own rendering, copied:
        #     u32 ea = ctx->gpr[A] + (u32)(s32)(d);
        #     ctx->gpr[D] = mem_read8(ctx, ea);
        #     ctx->gpr[A] = ea;
        # The order matters when D == A (the load writes D, then A = EA, so the final value is EA).
        # 5c.46 AP-CH: `lhzu` is the halfword form (`// 800DD9B4: lhzu r0, 2(r31)` ->
        # `gpr[0] = mem_read16(ctx, ea); gpr[31] = ea;`) and was the one refusal on `wcsncpy` 0.166 %
        # and `wcslen` 0.128 %, i.e. the wide-string pair.
        # 5c.46 AP-EQ (BATCH 3): the FLOAT update forms join the same rule - `lfsu` 13 chunk sites,
        # `lfsux` 8, `lfdu` 2 - because `fn_8009E1E4`/`atn_HUD_projectWorldPoints` are refused on them.
        # The chunk's `lfsu`/`lfsux` shape (verbatim below) also writes `ps1[D]`, exactly like `lfs`
        # (AP-DM's rule), and `lfdu` writes the double only. An indexed form with rA = 0 is reserved
        # by the ISA (no address, no update) and is refused.
        indexed = kind.endswith('ux')
        if kind in ('lfsu', 'lfdu'):
            m = re.match(r'f(\d+), ' + IMM + r'\((r\d+)\)$', ops)
            if not m:
                raise Refuse(ops)
            d, off, base = int(m.group(1)), int(m.group(2)), m.group(3)
            if base == 'r0':
                raise Refuse('%s with rA = 0' % kind)   # reserved by the ISA: no address, no update
            ea, upd = ea_of(base, off), reg(base)
        elif indexed:
            # 5c.46 AP-EQ: every indexed update form is `<c><D>, rA, rB` - `lfsux f0, r6, r30` and
            # `lwzux r4, r8, r0` alike. The first version of this arm matched only the FLOAT form, so
            # an integer `lwzux` (208 chunk sites) fell through to `Refuse(ops)` and reported the
            # operands as a mnemonic ("r4, r8, r0") - the double gap caught by its own second price.
            m = re.match(r'([fr])(\d+), r(\d+), r(\d+)$', ops)
            if not m:
                raise Refuse(ops)
            d, a, b = int(m.group(2)), int(m.group(3)), int(m.group(4))
            if a == 0:
                raise Refuse('%s with rA = 0' % kind)
            ea, upd = 'cpu->gpr[%d] + cpu->gpr[%d]' % (a, b), a
        else:
            m = re.match(r'r(\d+), ' + IMM + r'\((r\d+)\)$', ops)
            if not m:
                raise Refuse(ops)
            d, off, base = int(m.group(1)), int(m.group(2)), m.group(3)
            if base == 'r0':
                raise Refuse('%s with rA = 0' % kind)   # reserved by the ISA: no address, no update
            ea, upd = ea_of(base, off), reg(base)
        if kind in ('lfsu', 'lfsux'):
            body.append('    { u32 ea = %s; f64 value = (f64)tls_ldf32(cpu, ea);'
                        ' cpu->fpr[%d] = value; cpu->ps1[%d] = value; cpu->gpr[%d] = ea; }'
                        '   /* %s %s */' % (ea, d, d, upd, kind, ops))
        elif kind in ('lfdu', 'lfdux'):
            body.append('    { u32 ea = %s; cpu->fpr[%d] = tls_ldf64(cpu, ea); cpu->gpr[%d] = ea; }'
                        '   /* %s %s */' % (ea, d, upd, kind, ops))
        elif kind in ('lwzu', 'lwzux'):
            body.append('    { u32 ea = %s; cpu->gpr[%d] = mem_read32(cpu, ea); cpu->gpr[%d] = ea; }'
                        '   /* %s %s */' % (ea, d, upd, kind, ops))
        elif kind in ('lhzu', 'lhzux'):
            body.append('    { u32 ea = %s; cpu->gpr[%d] = mem_read16(cpu, ea); cpu->gpr[%d] = ea; }'
                        '   /* %s %s */' % (ea, d, upd, kind, ops))
        else:
            body.append('    { u32 ea = %s; cpu->gpr[%d] = mem_read8(cpu, ea); cpu->gpr[%d] = ea; }'
                        '   /* %s %s */' % (ea, d, upd, kind, ops))
    elif kind == 'fsel':
        # 5c.46 AP-EQ (BATCH 3): `fsel fD, fA, fB, fC` - 149 chunk sites, absent from the table, and
        # the one refusal on `fn_800B5528`. The chunk's own text, verbatim:
        #     // 800590EC: fsel f7, f5, f3, f1
        #     ctx->fpr[7] = (ctx->fpr[5] >= 0.0) ? ctx->fpr[3] : ctx->fpr[1];
        # so it is a C ternary on the DOUBLE fpr, writing fpr[D] only (no ps1 half, unlike `lfs`),
        # and a NaN `fA` takes the `fC` arm because `>=` is false for NaN - which is the chunk's
        # behaviour even though the ISA's text says a NaN selects `fB`; the CHUNK is the reference.
        m = re.match(r'f(\d+), f(\d+), f(\d+), f(\d+)$', ops)
        if not m:
            raise Refuse(ops)
        d, a, b, c = (int(x) for x in m.groups())
        body.append('    cpu->fpr[%d] = (cpu->fpr[%d] >= 0.0) ? cpu->fpr[%d] : cpu->fpr[%d];'
                    '   /* fsel %s */' % (d, a, b, c, ops))
    elif kind == 'mfmsr':
        # 5c.46 AP-CF: `mfmsr rD` is `ctx->gpr[D] = ctx->msr;` in the chunk, verbatim. It was the one
        # refusal on fn_805ED2C0 (0.527 % of sampled dispatches), and the register comparison covers
        # the result because gpr[] is compared on every piece call.
        m = re.match(r'r(\d+)$', ops)
        if not m:
            raise Refuse(ops)
        d = int(m.group(1))
        body.append('    cpu->gpr[%d] = cpu->msr;   /* mfmsr r%d */' % (d, d))
    elif kind == 'dcbz_l':
        # 5c.46 AP-EH: THE LOCKED-CACHE ZERO-FILL, and the ONE instruction here that can raise an
# exception. The chunk's own text (chunk_0378_text1_805EC1C0.c at 0x805ED34C) is
        #     { u32 ea = ctx->gpr[6] + ctx->gpr[3];
        #       ppc_dcbz_l(ctx, ea, 0x805ED34Cu);
        #       if (ctx->exception) return; }
        # so the body CALLS THE SAME CORE HELPER (AP-CG's rule - it owns the HID2[LCE] and MSR[PR]
        # checks, the locked-cache slot fill and the stores) and ends the block when the helper
        # raised. `return <pc>` is the pc the chunk's own label had set; with ctx->exception set the
        # chassis stops the guest loop before dispatching it (host_runner.c:3015).
        m = re.match(r'r(\d+), r(\d+)$', ops)
        if not m:
            raise Refuse(ops)
        ra, rb = int(m.group(1)), int(m.group(2))
        body.append('    { u32 ea = cpu->gpr[%d] + cpu->gpr[%d];' % (ra, rb))
        body.append('      ppc_dcbz_l(cpu, ea, 0x%su);' % pc)
        body.append('      if (cpu->exception) return 0x%su; }   /* dcbz_l %s - the exception ends '
                    'the block */' % (pc, ops))
    elif kind == 'isync':
        # 5c.46 AP-EH: `isync` is a memory fence in the chunk - `ppc_memory_fence();`, the core's
        # own helper (cpu.h:412) - and calling THE SAME helper is AP-CG's rule, so the body cannot
        # disagree with the reference about the fence. It was the last refusal on fn_805ED2C0,
        # which issues one after the HID2 write that turns the data cache off.
        body.append('    ppc_memory_fence();   /* isync - the chunk calls the same core helper */')
    elif kind in ('mtmsr', 'mfhid2', 'mthid2'):
        # 5c.46 AP-EH: THE MSR / HID2 MOVES, each the chunk's own line, copied verbatim from
        # chunk_0378_text1_805EC1C0.c:
        #     // 805ED2C8: mtmsr r5   ->  ctx->msr = ctx->gpr[5];
        #     // 805ED3E8: mfhid2 r4  ->  ctx->gpr[4] = ctx->hid2;
        #     // 805ED3F0: mthid2 r4  ->  ctx->hid2 = ctx->gpr[4];
        # None of the three reaches `ppc_fallback_instruction`, so none is a fallback: they are
        # ordinary state moves and the piece does NOT end at them. `mtmsr` was the one refusal on
        # fn_805ED2C0 (0.527 % of sampled dispatches) and `mfhid2`/`mthid2` the two on `LCDisable`'s
        # loop tail (0.215 %). The register comparison covers BOTH registers on every piece call
        # (host_runner.c records oracle_msr/oracle_hid2 beside the 32 GPRs).
        m = re.match(r'r(\d+)$', ops)
        if not m:
            raise Refuse(ops)
        d = int(m.group(1))
        if kind == 'mtmsr':
            body.append('    cpu->msr = cpu->gpr[%d];   /* mtmsr r%d */' % (d, d))
        elif kind == 'mfhid2':
            body.append('    cpu->gpr[%d] = cpu->hid2;   /* mfhid2 r%d */' % (d, d))
        else:
            body.append('    cpu->hid2 = cpu->gpr[%d];   /* mthid2 r%d */' % (d, d))
    elif kind in ('sthbrx', 'stwbrx'):
        m = re.match(r'r(\d+), r(\d+), r(\d+)$', ops)
        if not m:
            raise Refuse(ops)
        s, a, b = (int(x) for x in m.groups())
        ea = 'cpu->gpr[%d]' % b if a == 0 else 'cpu->gpr[%d] + cpu->gpr[%d]' % (a, b)
        if kind == 'sthbrx':
            body.append('    { u32 ea = %s; u16 v = (u16)cpu->gpr[%d];'
                        ' mem_write8(cpu, ea, (u8)(v & 0xFFu));'
                        ' mem_write8(cpu, ea + 1u, (u8)(v >> 8)); }   /* sthbrx %s */'
                        % (ea, s, ops))
        else:
            body.append('    { u32 ea = %s; u32 v = cpu->gpr[%d];'
                        ' mem_write8(cpu, ea, (u8)(v & 0xFFu));'
                        ' mem_write8(cpu, ea + 1u, (u8)((v >> 8) & 0xFFu));'
                        ' mem_write8(cpu, ea + 2u, (u8)((v >> 16) & 0xFFu));'
                        ' mem_write8(cpu, ea + 3u, (u8)(v >> 24)); }   /* stwbrx %s */'
                        % (ea, s, ops))
    elif kind in ('srawi.', 'sraw.', 'neg.', 'extsb.', 'extsh.'):
        base_kind = kind[:-1]
        if base_kind == 'srawi':
            m = re.match(r'r(\d+), r(\d+), (\d+)$', ops)
            d, a, sh = (int(x) for x in m.groups())
            # The record form also writes CA (xer bit 29), which a following subfe/addze reads.
            body.append('    { u32 value = cpu->gpr[%d]; bool ca;' % a)
            body.append('      if (%du == 0u) ca = false;' % sh)
            body.append('      else ca = (value & 0x80000000u) && ((value << (32u - %du)) != 0);'
                        % sh)
            body.append('      cpu->gpr[%d] = (u32)((s32)value >> %du);' % (d, sh))
            body.append('      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }')
        elif base_kind == 'sraw':
            m = re.match(r'r(\d+), r(\d+), r(\d+)$', ops)
            d, a, b = (int(x) for x in m.groups())
            body.append('    { u32 sh = cpu->gpr[%d] & 63u; u32 value = cpu->gpr[%d];'
                        ' bool ca = false;' % (b, a))
            body.append('      if (sh > 31u) { cpu->gpr[%d] = (value & 0x80000000u) ?'
                        ' 0xFFFFFFFFu : 0u; ca = (value & 0x80000000u) != 0; }' % d)
            body.append('      else { cpu->gpr[%d] = (u32)((s32)value >> sh); ca = sh == 0u ? false'
                        ' : ((value & 0x80000000u) && ((value << (32u - sh)) != 0)); }' % d)
            body.append('      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }')
        elif base_kind == 'neg':
            m = re.match(r'r(\d+), r(\d+)$', ops)
            d, a = int(m.group(1)), int(m.group(2))
            body.append('    cpu->gpr[%d] = (u32)(0u - cpu->gpr[%d]);   /* %s */' % (d, a, kind))
        elif base_kind == 'extsb':
            m = re.match(r'r(\d+), r(\d+)$', ops)
            d, a = int(m.group(1)), int(m.group(2))
            body.append('    cpu->gpr[%d] = (u32)(s32)(s8)cpu->gpr[%d];   /* %s */' % (d, a, kind))
        else:
            m = re.match(r'r(\d+), r(\d+)$', ops)
            d, a = int(m.group(1)), int(m.group(2))
            body.append('    cpu->gpr[%d] = (u32)(s32)(s16)cpu->gpr[%d];   /* %s */' % (d, a, kind))
        body += _cr0_lines('cpu->gpr[%d]' % d)
    elif kind in ('b', 'bc', 'bclr'):
        # 5c.46 AP-DH: ONLY inside a region, where every edge is rendered and every exit is the
        # body's own. The linear path never sees these (port_split_bl cuts pieces so that it does
        # not), so reaching here without a region is a planner disagreement, not a translator gap.
        if region is None:
            raise Refuse('%s in a piece that is not a region' % kind)
        aset, boundary, base, yields, conts, edges, selfdc = region
        # 5c.46 AP-DI: THE LOOP HAND-OVER. A back edge is not a goto: the chunk never runs a loop
        # inline. `emit_direct_branch` gives a back edge one of two shapes and BOTH end the
        # ORIGINAL's block at the loop head, so the body must do the same and the row names that head:
        #   cond    `if (downcount <= -BUDGET) { pc = head; return; } goto label_head;`
        #   always  `pc = head; return;`   (an mftb/mfspr(TBL/TBU) body - the CFG refuses to loop it
        #                                   directly - or a `bl` back edge, which is handled above)
        # The test is the chunk's own and runs against the dispatch's decrementer, which is why a
        # yielding body also pays the chunk's per-block costs (the `DC` lines): without them the test
        # fires at a different iteration and the row moves the timeline AND charges wrong.
        y = yields.get(int(pc, 16)) if yields else None
        if y is not None:
            head, cond = y
            if not cond:
                body.append('    return 0x%08Xu;   /* %s: the chunk hands the loop head over on '
                            'every pass */' % (head, ops))
                return
            if kind == 'b':
                # 5c.46 AP-DK: AN UNCONDITIONAL BACK EDGE CAN STILL PAY THE SUSPEND TEST. The `always`
                # shape above is `emit_direct_branch`'s REFUSAL case (the CFG would not loop it: an
                # mftb/mfspr(TBL|TBU) in the body, or a backward `bl`) and it emits a bare
                # `pc = head; return;`. The ordinary case is the test - and the chunk writes it for
                # `b` exactly as it does for `bc`, only without a CR condition to evaluate:
                #     if (downcount <= -BUDGET) { pc = 0x8046EA48; return; }
                #     goto label_8046EA48;
                # (measured in chunk_0282_text1_8046C1C0.c at 0x8046EA8C, 0x8046EB54, 0x8046EB5C).
                # Refusing it was wrong: this is the same loop hand-over, so it renders as the same
                # test, with no `cr` half.
                body.append('    if (cpu->downcount <= tls_oracle_chain_threshold())')
                body.append('        return 0x%08Xu;   /* loop yield: hand the head back */' % head)
                body.append('    goto label_%08X;   /* %s */' % (head, ops))
                return
            bo, bi, tgt = _bc_operands(ops, True)
            body.append('    if (%s) {' % _cr_test(bo, bi))
            # The chunk writes `ctx->downcount <= -(s64)DOLRECOMP_C_LOOP_CYCLE_BUDGET`, a macro that
            # only the generated chunk header defines; a native body includes cpu/cpu.h, so it asks
            # the SAME threshold through the accessor the manifest already declares (it is
            # `-(s64)DOLRECOMP_C_LOOP_CYCLE_BUDGET`, one line in host_runner.c, so the two cannot
            # drift). This is the chunk's own hand-over test, not a re-derivation of it.
            body.append('        if (cpu->downcount <= tls_oracle_chain_threshold())')
            body.append('            return 0x%08Xu;   /* loop yield: hand the head back */' % head)
            body.append('        goto label_%08X;' % tgt)
            body.append('    }   /* %s */' % ops)
            return
        def _edge(tgt):
            # An edge that stays in the region is a label; one that leaves it is an EXIT (the chunk's
            # own `pc = <target>; return;`), which the body performs by returning the pc.
            return ('goto label_%08X;' % tgt) if tgt in aset else ('return 0x%08Xu;' % tgt)
        def _edge_charge(tgt):
            # 5c.46 AP-DP: the leader this transfer enters charges its block cost HERE, because the
            # path it enters from is the function's inline copy and not the counted-loop helper -
            # the helper's own head already paid for the loop's path, so the label carries nothing.
            e = edges.get(int(pc, 16)) if edges else None
            if e and e[0] == tgt:
                return 'cpu->downcount -= %du; ' % e[1]
            return ''
        if kind == 'b':
            tgt = _last_target(ops)
            body.append('    %s%s   /* b %s */' % (_edge_charge(tgt), _edge(tgt), ops))
            return
        if kind == 'bclr':
            bo, bi, _ = _bc_operands(ops, False)
            body.append('    if (%s) return cpu->lr;   /* %s */' % (_cr_test(bo, bi), ops))
            return
        bo, bi, tgt = _bc_operands(ops, True)
        charge = _edge_charge(tgt)
        if charge and tgt in aset:
            body.append('    if (%s) { %s%s }   /* %s */'
                        % (_cr_test(bo, bi), charge, _edge(tgt), ops))
        else:
            body.append('    if (%s) %s   /* %s */' % (_cr_test(bo, bi), _edge(tgt), ops))
    elif kind in ('bctrl', 'bctr', 'blrl'):
        # 5c.46 AP-EA: THE DYNAMIC EXIT. The chunk's own text for each of these is an unconditional
        #     { u32 target = ctx->ctr & ~3u;            (or ctx->lr for blrl)
        #       ...; ctx->lr = <pc+4>;                  (bctrl/blrl only - the LINK)
        #       ctx->pc = target; return; }
        # i.e. the ORIGINAL's dispatch ENDED here whatever the target is, so the body hands the
        # computed target to the chassis and the chassis dispatches it - the same physics as the
        # cross-chunk `bl` exit, one step less knowable. The row says `dyn`, which is also what tells
        # the probe to stop the oracle after this one dispatch (tls_native_probe_dyn), because the
        # stop pc is data-dependent too.
        #
        # It is rendered as an EXIT only: in a region that is its own vertex (the region walk stopped
        # here), and in a linear piece it must be the last instruction (the planner cuts a linked form
        # at site+4, so the continuation is another piece). Anything else is a planner disagreement
        # about where the piece ended, and is refused rather than rendered as a mid-body return.
        if region is None and not last:
            raise Refuse('%s at 0x%s is not the end of the piece' % (kind, pc))
        if kind == 'bctrl':
            body.append('    cpu->lr = 0x%08Xu;   /* the chunk\'s bctrl link */' % (int(pc, 16) + 4))
            body.append('    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the '
                        'chassis dispatches it */')
        elif kind == 'blrl':
            body.append('    { u32 tls_t = cpu->lr & ~3u; cpu->lr = 0x%08Xu;'
                        ' return tls_t; }   /* blrl: link to our successor, jump through the old lr */'
                        % (int(pc, 16) + 4))
        else:
            body.append('    return cpu->ctr & ~3u;   /* bctr: the target is DATA-DEPENDENT - the '
                        'chassis dispatches it, and lr is untouched (no link) */')
    elif kind in ('bcctrl', 'bcctr', 'bclrl'):
        # The conditional/`bclrl` indirect forms: they need a CR test AND a fall-through edge (the
        # not-taken path continues at pc+4). Zero of these occur in this binary (0 of 6 763 indirect
        # instructions), so they are refused rather than emitted half-rendered.
        raise Refuse('%s (conditional indirect transfer: not emitted by this code, and the binary '
                     'contains none)' % kind)
    elif kind in ('nop',):
        body.append('    /* nop */')
    elif kind in ('dcbt', 'dcbtst'):
        # 5c.46 AP-CF: the DATA CACHE TOUCH hints do nothing, and that is the REFERENCE's own answer,
        # not an approximation: the chunk renders them as `(void)ctx;` (`// 80006324: dcbt 0, r4` in
        # chunk_0000_text0_80004000.c). Their siblings are NOT the same thing and are still refused -
        # `dcbf`/`dcbi`/`dcbst` reach `ppc_fallback_instruction`, which raises an ILLEGAL program
        # exception and ENDS the block, so a piece containing one is a different row form.
        body.append('    (void)cpu;   /* %s %s - the chunk renders this as (void)ctx */' % (kind, ops))
    elif fbset and int(pc, 16) in fbset:
        # 5c.46 AP-EH: THE FALLBACK INSTRUCTION - the ONE form the chunks render as
        # `ppc_fallback_instruction(ctx, <raw>, <cia>); return;` (~100 distinct mnemonics over the
        # 459 chunks: mtspr, mtsprg1/2/3, mfspr, mthid0, dcbf, dcbst, icbi, dcbi, ...). With the
        # runner's hook installed (recomp/replacements.c:157) it is a NO-OP that advances
        # `cpu->pc = cia + 4` and RETURNS, so the ORIGINAL's block ENDED here: the body ends here
        # too and hands pc+4 to the chassis. Placed at the END of the table on purpose - a BACK
        # EDGE is also a YIELD atom, and rendering it here would skip its condition (which is what
        # decrements CTR for a `bdnz`). The target comes from the plan's own FALLBACK annotation,
        # so the value is never typed twice.
        if region is None and not last:
            raise Refuse('%s at 0x%s is a fallback instruction and is not the end of a linear piece'
                         % (kind, pc))
        body.append('    return 0x%08Xu;   /* %s: ppc_fallback_instruction - a NO-OP that ENDS the '
                    'block; the chassis dispatches pc+4 */' % (fbset[int(pc, 16)], kind))
    else:
        raise Refuse(kind + ' ' + ops)

def region_lr_slot(ins, is_entry):
    """(off|None, why): the frame slot every return in a REGION restores lr from.

    A region's `blr`/`bclr` returns the CALLER's lr, which the epilogue loaded with `mtlr rX` from
    `[r1 + off]`; that offset is the manifest's `ret:<off>` and the slot the probe replaces with the
    oracle sentinel (5c.46 AP-DF). Tracked in ADDRESS ORDER, because the region is a control-flow
    graph, not one path - but this code puts the epilogue in one place, so every return must name the
    same slot, and a disagreement is refused rather than guessed.

    5c.46 AP-DH: a region that NEVER writes lr (`no mtlr`) needs no slot at all - its `blr` returns
    the lr the chassis dispatched it with, which for the FUNCTION'S ENTRY piece is exactly the
    caller's continuation. That is what `fn_800C0900` is (a 336-byte switch with five `blr` exits and
    no frame); for a mid-function piece the same shape would return its own pc, so it stays refused.

    5c.46 AP-DH: THE OFFSET IS ENTRY-RELATIVE, and the first region batch proved it the hard way.
    The probe writes its sentinel at `ctx->gpr[1] + off`, and ctx->gpr[1] is the r1 the dispatch
    ARRIVED with. A mid-function piece is dispatched with r1 already at the frame, so its
    `lwz r0, 52(r1)` is at entry_sp + 52 - that is why AP-DF's 16 returning pieces were right. An
    ENTRY piece runs the prologue first: `stwu r1, -48(r1)` moves r1 to entry_sp - 48, so its
    `stw r0, 52(r1)` / `lwz r0, 52(r1)` is at entry_sp + 4 and the sentinel written at +52 was never
    read - the epilogue restored the REAL lr, the oracle chained into the caller, and the mismatch
    surface was a garbage pc (0x3F800000, the float 1.0f) with guard 0. Measured on the first row of
    the first region batch (0x80013DC4, actor_validateIndex). So the walk carries r1's own
    adjustment (`stwu`/`addi r1`) and reports `sp_delta + off`.
    """
    last_lwz = {}
    cur = None
    wrote_lr = False
    sp = 0
    seen = []
    for addr, kind, ops in ins:
        if kind in ('stwu', 'stwu.'):
            m = re.match(r'r1, ' + IMM + r'\(r1\)$', ops)
            if m:
                sp += int(m.group(1))
        elif kind == 'addi':
            m = re.match(r'r1, r1, ' + IMM + '$', ops)
            if m:
                sp += int(m.group(1))
        elif kind in ('lwz', 'lwzu'):
            m = re.match(r'(r\d+), (-?\d+)\(r1\)$', ops)
            if m:
                last_lwz[m.group(1)] = int(m.group(2)) + sp
        elif kind == 'mtlr':
            reg = ops.strip()
            cur = last_lwz.get(reg)
            wrote_lr = True
        elif kind in ('blr', 'bclr'):
            seen.append((addr, kind, cur))
    if not seen:
        return None, None                      # no return exit: the row is 4 columns
    if is_entry:
        # 5c.46 AP-DH: THE ENTRY PIECE NEEDS NO SENTINEL AT ALL. Its own prologue does
        # `mflr r0; stw r0, off(r1)` and its epilogue does `lwz r0, off(r1); mtlr r0; blr`, so the
        # value round-trips and the return address is the lr the CHASSIS dispatched with - which is
        # the caller's continuation by construction (a call or a tail put it there). So the body
        # returns cpu->lr and the row is 4 columns. Planting a sentinel in the frame here is not just
        # unnecessary, it is WRONG: the probe would read that slot before the piece runs, and for an
        # entry piece the slot holds the CALLER's linkage garbage (the function has not saved its lr
        # yet) - measured on 0x80013DC4, where the body returned the garbage value and the oracle's
        # epilogue restored its own sentinel, so the run never stopped where the row said.
        return None, None
    if not wrote_lr:
        # 5c.46 AP-EJ: A NON-ENTRY PIECE THAT NEVER WRITES lr RETURNS THE DISPATCH lr, AND THAT IS
        # THE SAME DATUM THE PROBE EXPECTS. This used to be refused ("it would return its own pc"),
        # which is what kept `str_parseInt` 0.039 % and `fn_806180B0` 0.016 % off the board: both are
        # leaf-shaped functions whose block HANDS OVER in mid-function (`b 0x800DC1C0` above, which
        # the chunk renders as `ctx->pc = ...; return;` - a real block boundary, so the planner cuts a
        # piece there) and whose tail piece ends in `blr` with no `mtlr` anywhere.
        #
        # Why `return cpu->lr` is right for that piece: the probe ALWAYS runs the oracle with
        # `s.lr = TLS_ORACLE_LR` (host_runner.c:638), so a return path ends at the sentinel no matter
        # which piece it is, and the expectation is
        #     expected = (pc_end == TLS_ORACLE_LR) ? entry_lr : pc_end      (host_runner.c:1261)
        # i.e. THE lr THE DISPATCH ARRIVED WITH - the exact value `return cpu->lr` reports. The entry
        # case above rests on the same identity; the only reason it was spelled separately is that an
        # entry piece also has the lr ROUND-TRIP through its own prologue, which this shape does not.
        # Measured before and after: str_parseInt's entry row alone ran 65 666 calls with 0 wrong pc,
        # and with this fragment's tail row in the same batch the two rows ran with 0 wrong pc / 0
        # wrong lr / 0 wrong register file over 3 520 gate frames (AP-EJ).
        return None, None
    offs = {s[2] for s in seen}
    if None in offs:
        a, k, _ = [s for s in seen if s[2] is None][0]
        return None, ('returns without naming the frame slot of lr (%s at 0x%s has no '
                      'lwz rX,off(r1) feeding its mtlr)' % (k, a))
    if len(offs) != 1:
        return None, ('returns from %d different frame slots (%s) - the row can name only one'
                      % (len(offs), ', '.join('r1+%d' % o for o in sorted(offs))))
    return offs.pop(), None


pieces, badsites = parse(plan_path)
emitted, refused = [], []
for pc, p in sorted(pieces.items(), key=lambda kv: kv[1]['piece']):
    rest = p['rest']
    bad = [a for a, k, o in p['ins'] if a in badsites]
    if bad:
        refused.append((p['piece'], pc, 'in-block callee leaves the chunk (site 0x%s)' % bad[0]))
        continue
    hz = store_hazard(p['ins'])
    if hz:
        refused.append((p['piece'], pc, hz))
        continue
    mh = re.match(r'runs out of the chunk at 0x([0-9A-F]{8})', rest)
    mr = re.match(r'REGION (\d+) insn\(s\), (\d+) exit\(s\), (\d+) yield\(s\), '
                  r'chunk 0x([0-9A-F]{8})\+0x4000', rest)
    if mr:
        # 5c.46 AP-DH: THE MULTI-EXIT ROW. The piece contains a branch, so the body is the whole
        # instruction set every path reaches (port_split_bl.region_of), rendered as C control flow:
        # each address is a label, each branch edge a `goto`, and each EXIT the body's own hand-over
        # - `cpu->lr = cont; return callee` at a cross-chunk call, `return cpu->lr` at a `blr`, and
        # `return <boundary>` where the stream runs off the chunk. One row covers all of them because
        # the row's value IS the pc the body stopped at, and the probe stops the original at the same
        # place (a call leaves the chunk, a return hits the frame-slot sentinel). No exit SET is
        # needed - that was the design guess, and the oracle's own stop already names the exit.
        base = int(mr.group(4), 16)
        n_yield = int(mr.group(3))
        # 5c.46 AP-EB: the planner appends `SELFDC` when a piece's in-block callee LEAVES the chunk.
        # Such a piece is ONE dispatch: the body pays the chunk's own cycle costs and hands over the
        # pc the callee's dispatch ended at (a `selfdc` row), which is the same form a yielding region
        # uses - with no back edge to yield at.
        p_selfdc = 'SELFDC' in rest
        if 'REFUSED:' in rest:
            refused.append((p['piece'], pc, rest.split('REFUSED:', 1)[1].strip())); continue
        if not p['ins']:
            refused.append((p['piece'], pc, 'empty region')); continue
        if n_yield != len(p['yield']):
            # The plan counted the back edges; the parsed YIELD lines are their identity. A
            # disagreement means the plan was written by an older planner - refuse rather than emit a
            # body that spins on a back edge the row did not name.
            refused.append((p['piece'], pc, 'plan says %d yield(s) but lists %d YIELD line(s)'
                            % (n_yield, len(p['yield'])))); continue
        lr_off, why = region_lr_slot(p['ins'], p['piece'] == 0 or 'FALLBACK-CONT' in rest)
        if why:
            refused.append((p['piece'], pc, why)); continue
        aset = {int(a, 16) for a, _, _ in p['ins']}
        body = []
        # 5c.46 AP-DI: ENTER AT THE PIECE'S OWN PC. A region is a CONTROL-FLOW GRAPH emitted in address
        # order, and a backward edge makes a member BELOW the piece's pc (the loop head) - so the first
        # label in the emitted sequence is not the entry, and the body would run the loop from its head
        # instead of from the pc the chassis dispatched. Measured on 0x800C0AF0 (a continuation inside a
        # loop): the body entered at the outer loop's head, took the in-loop `bl` exit and returned the
        # callee pc, while the oracle - which starts at the row's pc - suspended at the inner loop head;
        # 2 948 414 of 2 987 729 checked rows reported MISMATCH-PC. AP-DH's regions were loop-free, so
        # every member sat ABOVE the pc and the bug could not fire.
        body.append('    goto label_%s;   /* the region is a graph: enter at the row\'s pc */' % pc)
        try:
            for addr, kind, ops in p['ins']:
                body.append('label_%s:;' % addr)
                # 5c.46 AP-DI: ONLY a YIELDING region pays the chunk's decrementer costs. A
                # loop-free region never has to decide anything from the decrementer, so its charge
                # is the probe's (the oracle's own cycles, AP-CJ) - and paying both would double-count.
                # 5c.46 AP-EB: a `selfdc` region is the other exception - its call-edge hand-over
                # tests compare against `ctx->downcount`, so it pays the same per-label costs a
                # yielding region does (the probe then charges no cycles at all).
                if (p['yield'] or p_selfdc) and int(addr, 16) in p['dc']:
                    body.append('    cpu->downcount -= %du;   /* the chunk pays this on entry */'
                                % p['dc'][int(addr, 16)])
                emit(addr, kind, ops, body, [], None, p['ins'], p['ibset'], False,
                     (aset, base + 0x4000, base, p['yield'], p['cont'], p['edge'], p_selfdc),
                     p['fb'])
        except Refuse as e:
            refused.append((p['piece'], pc, str(e))); continue
        emitted.append({'pc': pc, 'piece': p['piece'], 'callee': None, 'cont': None,
                        'body': body, 'ins': p['ins'], 'lr_off': lr_off, 'region': True,
                        'yield': sorted({h for h, _c in p['yield'].values()}),
                        'selfdc': p_selfdc,
                        # 5c.46 AP-EA: an indirect transfer is an EXIT of this region, so its target
                        # is data-dependent and the row says `dyn` - unless the row already yields or
                        # is `selfdc` (both stop the oracle after one dispatch, which is the same
                        # contract, and their 5th columns already say so).
                        'dyn': (not p['yield'] and not p_selfdc)
                               and any(m in ('bctrl', 'bctr', 'blrl') for _a, m, _o in p['ins']),
                        'ret_plain': lr_off is None and
                        any(m in ('blr', 'bclr') for _a, m, _o in p['ins'])})
        continue
    if mh:
        # 5c.46 AP-DG: THE PIECE THAT RUNS OFF A 16 KiB CHUNK BOUNDARY. The recompiler ends every chunk
        # file with `ctx->pc = <next chunk base>; return;`, so the ORIGINAL's block ended there and the
        # chassis dispatched the next chunk as its own block. The row is therefore a plain 4-column
        # `pc` row: the body renders the straight-line stream and returns the boundary pc, which is
        # exactly what the oracle's chunk-exit stop reports as pc_end. It charges 0 (guard = 0 for a
        # stream with no loop yield) and the dispatch it costs is the one the original spent.
        handover = mh.group(1)
        why = None
        if not p['ins']:
            why = 'empty instruction stream'
        elif p['ins'][-1][1] in ('bl', 'blr'):
            why = 'ends in a transfer at the chunk boundary'
        if why:
            refused.append((p['piece'], pc, why)); continue
        body, callees = [], []
        last = len(p['ins']) - 1
        try:
            for i, (addr, kind, ops) in enumerate(p['ins']):
                emit(addr, kind, ops, body, callees, None, p['ins'], p['ibset'], i == last,
                         None, p['fb'])
        except Refuse as e:
            refused.append((p['piece'], pc, str(e))); continue
        body.append('    return 0x%su;   /* runs off the 16 KiB chunk boundary */' % handover)
        emitted.append({'pc': pc, 'piece': p['piece'], 'callee': None, 'cont': None,
                        'body': body, 'ins': p['ins'], 'lr_off': None, 'handover': handover})
        continue
    mid = re.match(r'indirect (\w+) at 0x([0-9A-F]{8})', rest)
    if mid:
        # 5c.46 AP-EA: THE DYNAMIC-EXIT PIECE. The piece ends at an indirect transfer, so its row has
        # no callee to name and no boundary pc the manifest could hold - `dyn` is the whole contract:
        # the body ends with the transfer and returns the target it computes. The planner cut the
        # piece at the transfer (a linked form's continuation is the next piece), so the transfer must
        # be the piece's own last instruction; anything else is a planner disagreement, not a body.
        mnem, site = mid.group(1), int(mid.group(2), 16)
        why = None
        if not p['ins']:
            why = 'empty instruction stream'
        elif p['ins'][-1][0] != mid.group(2):
            why = ('the plan says the indirect exit is at 0x%s but the piece ends at 0x%s'
                   % (mid.group(2), p['ins'][-1][0]))
        elif p['ins'][-1][1] != mnem:
            why = 'the plan says `%s` at 0x%s but the piece ends in `%s`' % (mnem, mid.group(2),
                                                                            p['ins'][-1][1])
        if why:
            refused.append((p['piece'], pc, why)); continue
        body, callees = [], []
        last = len(p['ins']) - 1
        try:
            for i, (addr, kind, ops) in enumerate(p['ins']):
                emit(addr, kind, ops, body, callees, None, p['ins'], p['ibset'], i == last,
                         None, p['fb'])
        except Refuse as e:
            refused.append((p['piece'], pc, str(e))); continue
        emitted.append({'pc': pc, 'piece': p['piece'], 'callee': None, 'cont': None,
                        'body': body, 'ins': p['ins'], 'dyn': True})
        continue
    m = re.match(r'call 0x([0-9A-F]{8}), continuation 0x([0-9A-F]{8})', rest)
    if not m and rest.startswith('returns (no call)'):
        # 5c.46 AP-DE: THE RETURNING PIECE. Every split's LAST piece ends in `blr` rather than handing
        # a callee over, so it is a 4-column `pc` row: no boundary, no continuation, and the body
        # returns the pc the chassis must continue at - the CALLER's lr, which the epilogue restored
        # from the frame (AP-CQ). Until this entry existed the table refused every one of them
        # ("not a plain cross-chunk call"), i.e. every function's epilogue stayed in the chunk.
        #
        # It is emitted only when the stream restores lr ITSELF (`mtlr rX`): the chassis dispatched
        # this piece with cpu->lr = the callee's continuation (the piece's own pc), so a piece that
        # returned cpu->lr without an mtlr would return its own pc and dispatch itself forever. The
        # other two preconditions are structural: the stream ends in blr, and any `bl` inside it is an
        # in-chunk call (an in-block call), never a cross-chunk hand-over.
        why = None
        if not p['ins'] or p['ins'][-1][1] != 'blr':
            why = 'returns but does not end in blr'
        else:
            for _, kind, ops in p['ins'][:-1]:
                if kind != 'bl':
                    continue
                mm = re.match(r'0x([0-9A-F]{8})$', ops)
                if not mm or mm.group(1) not in p['ibset']:
                    why = 'returns with a cross-chunk call inside'
                    break
        if why:
            refused.append((p['piece'], pc, why)); continue
        # 5c.46 AP-DE: the offset the epilogue restores lr FROM - the manifest's ret:<off> and
        # the slot tls_native_probe_piece_return() replaces with the oracle sentinel, which makes
        # the original's blr leave every chunk and stop at the piece's own return. 5c.46 AP-DH: the
        # offset is ENTRY-relative (see region_lr_slot), because the sentinel is written at
        # ctx->gpr[1] + off and gpr[1] is the r1 the dispatch arrived with - so a piece that runs
        # its own `stwu` first must subtract the frame it built.
        lr_off, why = region_lr_slot(p['ins'], p['piece'] == 0 or 'FALLBACK-CONT' in rest)
        if why:
            refused.append((p['piece'], pc, why)); continue
        body, callees = [], []
        last = len(p['ins']) - 1
        try:
            for i, (addr, kind, ops) in enumerate(p['ins']):
                emit(addr, kind, ops, body, callees, None, p['ins'], p['ibset'], i == last,
                         None, p['fb'])
        except Refuse as e:
            refused.append((p['piece'], pc, str(e))); continue
        emitted.append({'pc': pc, 'piece': p['piece'], 'callee': None, 'cont': None,
                        'body': body, 'ins': p['ins'], 'lr_off': lr_off,
                        'ret_plain': lr_off is None})
        continue
    if not m:
        refused.append((p['piece'], pc, 'not a plain cross-chunk call')); continue
    callee_pc, cont = m.group(1), m.group(2)
    if not p['ins'] or p['ins'][-1][1] != 'bl':
        refused.append((p['piece'], pc, 'does not end in bl')); continue
    body, callees = [], []
    last = len(p['ins']) - 1
    try:
        for i, (addr, kind, ops) in enumerate(p['ins']):
            emit(addr, kind, ops, body, callees, cont, p['ins'], p['ibset'], i == last,
                         None, p['fb'])
    except Refuse as e:
        refused.append((p['piece'], pc, str(e))); continue
    emitted.append({'pc': pc, 'piece': p['piece'], 'callee': callee_pc, 'cont': cont,
                    'body': body, 'ins': p['ins']})

print('emitted %d piece(s), refused %d' % (len(emitted), len(refused)))
for r in refused[:40]:
    print('  refused piece %2d %s: %s' % r)
def row_cols(e):
    """(5th column, evidence note) for one emitted row. 5c.46 AP-DI: the column is an ATOM LIST, so a
    region that both returns through its frame slot and hands a loop head over can say both.
    5c.46 AP-EA: and `dyn` is an atom too - the row's own exit is an INDIRECT transfer, so the pc it
    returns is computed at run time and the oracle must stop after one dispatch."""
    atoms = ['yield:0x%08X' % h for h in e.get('yield', [])]
    if e.get('dyn'):
        atoms.append('dyn')
    if e.get('selfdc'):
        atoms.append('selfdc')
    if e.get('handover') is not None:
        return ','.join(atoms), ('piece %d (runs off the chunk boundary at 0x%s)'
                                 % (e['piece'], e['handover']))
    if e.get('callee') is not None:
        return '0x%s\t0x%s' % (e['callee'], e['cont']), 'piece %d' % e['piece']
    if e.get('lr_off') is not None:
        atoms.insert(0, 'ret:%d' % e['lr_off'])
        return (','.join(atoms), 'piece %d (returns the caller\'s lr from r1+%d - 4 columns?)'
                % (e['piece'], e['lr_off']))
    if e.get('dyn'):
        return (','.join(atoms), 'piece %d (indirect exit: the body returns the target it computes)'
                % e['piece'])
    return (','.join(atoms), 'piece %d (returns cpu->lr)' % e['piece'])


if '--write' in sys.argv:
    lines = []
    for e in emitted:
        col5, note = row_cols(e)
        lines.append('// PORT-ROW: 0x%s  tls_native_fn_%s  pc  none%s   # %s'
                     % (e['pc'], e['pc'], ('  ' + col5) if col5 else '', note))
    lines.append('#include <string.h>')
    lines.append('#include <math.h>')
    lines.append('#include "cpu/cpu.h"')
    lines.append('/* tls_native_guest_call (recomp/tls_native_decls.h, generated from the manifest). */')
    lines.append('#include "tls_native_decls.h"')
    lines.append('')
    lines.append('static f32 tls_f32_of(u32 bits) { f32 v; memcpy(&v, &bits, sizeof(v)); return v; }')
    lines.append('static u32 tls_f32_bits(f32 v) { u32 b; memcpy(&b, &v, sizeof(b)); return b; }')
    lines.append('static f32 tls_ldf32(CPUState* cpu, u32 ea) { return tls_f32_of(mem_read32(cpu, ea)); }')
    lines.append('static void tls_stf32(CPUState* cpu, u32 ea, f32 v) { mem_write32(cpu, ea, tls_f32_bits(v)); }')
    lines.append('static f64 tls_ldf64(CPUState* cpu, u32 ea) { u64 b = mem_read64(cpu, ea); f64 v; memcpy(&v, &b, sizeof(v)); return v; }')
    lines.append('static void tls_stf64(CPUState* cpu, u32 ea, f64 v) { u64 b; memcpy(&b, &v, sizeof(b)); mem_write64(cpu, ea, b); }')
    lines.append('static u64 tls_f64_bits(f64 v) { u64 b; memcpy(&b, &v, sizeof(b)); return b; }')
    lines.append('static f64 tls_f64_from_bits(u64 b) { f64 v; memcpy(&v, &b, sizeof(v)); return v; }')
    lines.append('static u32 tls_rotl32(u32 x, u32 n) { n &= 31u; return n ? ((x << n) | (x >> (32u - n))) : x; }')
    # 5c.46 AP-EI: the chunk's SINGLE-precision bit conversion, copied verbatim from the recompiler's own
    # header (tools/DolRecomp/src/backend/emitter.c, dolrecomp_f32_from_bits / dolrecomp_f32_to_bits).
    # `ps_neg`/`ps_abs`/`ps_nabs` are defined on this representation, and it is NOT `(f32)x`: the
    # f64->f32 direction TRUNCATES toward zero (no round-to-nearest) and FLUSHES denormals, so a C cast
    # would give a different answer for any fpr that reached the pair through an `lfd`.
    lines.append('static f64 tls_ps_from_bits(u32 bits) {'
                 ' u64 x = bits; u64 exp = (x >> 23) & 0xFFu; u64 frac = x & 0x007FFFFFu; u64 result;'
                 ' if (exp > 0 && exp < 255) {'
                 '  u64 y = !(exp >> 7); u64 z = (y << 61) | (y << 60) | (y << 59);'
                 '  result = ((x & 0xC0000000u) << 32) | z | ((x & 0x3FFFFFFFu) << 29);'
                 ' } else if (exp == 0 && frac != 0) {'
                 '  exp = 1023 - 126;'
                 '  do { frac <<= 1; exp -= 1; } while ((frac & 0x00800000u) == 0);'
                 '  result = ((x & 0x80000000u) << 32) | (exp << 52) | ((frac & 0x007FFFFFu) << 29);'
                 ' } else {'
                 '  u64 y = exp >> 7; u64 z = (y << 61) | (y << 60) | (y << 59);'
                 '  result = ((x & 0xC0000000u) << 32) | z | ((x & 0x3FFFFFFFu) << 29);'
                 ' }'
                 ' f64 value; memcpy(&value, &result, sizeof(value)); return value; }')
    lines.append('static u32 tls_ps_to_bits(f64 value) {'
                 ' u64 bits; memcpy(&bits, &value, sizeof(bits));'
                 ' u32 exp = (u32)((bits >> 52) & 0x7FFu);'
                 ' if (exp > 896 || (bits & 0x7FFFFFFFFFFFFFFFull) == 0)'
                 '  return (u32)(((bits >> 32) & 0xC0000000u) | ((bits >> 29) & 0x3FFFFFFFu));'
                 ' if (exp >= 874) {'
                 '  u32 result = (u32)(0x80000000u | ((bits & 0x000FFFFFFFFFFFFFull) >> 21));'
                 '  result >>= 905 - exp; result |= (u32)((bits >> 32) & 0x80000000u); return result;'
                 ' }'
                 ' return (u32)(((bits >> 32) & 0xC0000000u) | ((bits >> 29) & 0x3FFFFFFFu)); }')
    lines.append('')
    for e in emitted:
        lines.append('u32 tls_native_fn_%s(CPUState* cpu) {' % e['pc'])
        lines.extend(e['body'])
        lines.append('}')
        lines.append('')
    open(out_c, 'w', encoding='utf-8', newline='\n').write('\n'.join(lines))
    rows = []
    for e in emitted:
        col5, note = row_cols(e)
        rows.append('0x%s\ttls_native_fn_%s\tpc\tnone%s\t# %s'
                    % (e['pc'], e['pc'], ('\t' + col5) if col5 else '', note))
    open(out_c + '.rows', 'w', encoding='utf-8', newline='\n').write('\n'.join(rows) + '\n')
    print('wrote', out_c, 'and .rows')
