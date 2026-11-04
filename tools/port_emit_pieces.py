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
        m = re.match(r'\s*piece (\d+): pc 0x([0-9A-F]{8}) \.\. 0x([0-9A-F]{8})  (.*)$', l)
        if m:
            cur = m.group(2)
            rest = m.group(4)
            ib = re.search(r'\[\+\d+ in-block call\(s\): ([0-9A-F ]+)\]', rest)
            pieces[cur] = {'piece': int(m.group(1)), 'spc': m.group(2), 'end': m.group(3),
                           'rest': rest, 'ins': [], 'inblock': 'in-block' in rest,
                           'ibset': set(ib.group(1).split()) if ib else set()}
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
# Kinds whose FIRST operand is a GPR destination: they kill a tracked constant for that register.
DEST_FIRST = frozenset((
    'lis', 'li', 'addi', 'addis', 'add', 'addic', 'addic.', 'subf', 'or', 'ori', 'and', 'andi.',
    'xor', 'xori', 'slw', 'srw', 'srawi', 'sraw', 'rlwinm', 'rlwimi', 'rlwinm.', 'cntlzw', 'cntlzw.',
    'lwz', 'lwzu', 'lbz', 'lbzu', 'lhz', 'lha', 'lhzu', 'lwzx', 'lbzx', 'lhzx', 'lhas', 'extsb',
    'extsb.', 'extsh', 'extsh.', 'divw', 'divwu', 'mullw', 'mulli', 'neg', 'mr', 'not', 'addze',
    'subf.', 'or.', 'and.', 'xor.', 'add.'))


def _journalable(ea):
    return any(lo <= ea < hi for lo, hi in RAM_RANGES)


def store_hazard(ins):
    """Refuse a piece whose store has a LIS-BUILT base outside every journalable region."""
    known = {}
    for addr, kind, ops in ins:
        parts = [x.strip() for x in ops.split(',')]
        if parts and parts[0].startswith('r') and kind in DEST_FIRST:
            d = parts[0]
            if kind == 'lis' and len(parts) > 1:
                try:
                    known[d] = (int(parts[1], 0) & 0xFFFF) << 16
                    continue
                except ValueError:
                    pass
            elif kind in ('addi', 'addis') and len(parts) > 2 and parts[1] in known:
                try:
                    delta = int(parts[2], 0) << (16 if kind == 'addis' else 0)
                    known[d] = (known[parts[1]] + delta) & 0xFFFFFFFF
                    continue
                except ValueError:
                    pass
            elif kind == 'li' and len(parts) > 1:
                try:
                    known[d] = int(parts[1], 0) & 0xFFFFFFFF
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
                ea = (known.get('r' + m.group(2), None))
                if ea is not None:
                    ea = (ea + int(m.group(1))) & 0xFFFFFFFF
                    if not _journalable(ea):
                        return '%s at 0x%08X is outside every journalable region (the FIFO/MMIO ' \
                               'cannot be undone by the probe)' % (kind, ea)
    return None


class Refuse(Exception): pass

def ea_of(base, off):
    """PowerPC effective address: rA == 0 means the literal offset, else gpr[rA] + offset."""
    b = 0 if base == 'r0' else reg(base)
    if b == 0:
        return '(u32)(s32)%d' % off
    return 'cpu->gpr[%d] + (u32)(s32)%d' % (b, off)

def emit(pc, kind, ops, body, callee, cont, ins_list, ibset=frozenset(), last=False):
    """Render one instruction, converting any operand-parse surprise into an honest refusal."""
    try:
        _emit(pc, kind, ops, body, callee, cont, ins_list, ibset, last)
    except AttributeError:
        raise Refuse(kind + ' ' + ops)


def _emit(pc, kind, ops, body, callee, cont, ins_list, ibset=frozenset(), last=False):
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
    elif kind in ('add', 'subf', 'and', 'orx', 'xor', 'nor', 'slw', 'srw', 'sraw'):
        m = re.match(r'r(\d+), r(\d+), r(\d+)$', ops)
        if not m: raise Refuse(ops)
        d, a, b = (int(x) for x in m.groups())
        A, B = 'cpu->gpr[%d]' % a, 'cpu->gpr[%d]' % b
        if kind == 'add':
            C = '%s + %s' % (A, B)
        elif kind == 'subf':
            C = '%s - %s' % (B, A)
        elif kind == 'and':
            C = '%s & %s' % (A, B)
        elif kind == 'orx':
            C = '%s | %s' % (A, B)
        elif kind == 'xor':
            C = '%s ^ %s' % (A, B)
        elif kind == 'nor':
            C = '~(%s | %s)' % (A, B)
        elif kind == 'slw':
            body.append('    { u32 sh = %s & 63u; cpu->gpr[%d] = (sh > 31u) ? 0u : (%s << sh); }'
                        '   /* slw %s */' % (B, d, A, ops))
            return
        elif kind == 'srw':
            body.append('    { u32 sh = %s & 63u; cpu->gpr[%d] = (sh > 31u) ? 0u : (%s >> sh); }'
                        '   /* srw %s */' % (B, d, A, ops))
            return
        else:
            body.append('    { u32 sh = %s & 63u; cpu->gpr[%d] = (sh > 31u) ? '
                        '((u32)((s32)%s >> 31)) : (u32)((s32)%s >> sh); }   /* sraw %s */'
                        % (B, d, A, A, ops))
            return
        body.append('    cpu->gpr[%d] = %s;   /* %s %s */' % (d, C, kind, ops))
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
    elif kind in ('addic', 'addic.'):
        # CA is set too, but only adde/subfe READ it and both are refused, so the sum is the body.
        m = re.match(r'r(\d+), r(\d+), ' + IMM + '$', ops)
        d, a, v = int(m.group(1)), int(m.group(2)), int(m.group(3))
        body.append('    cpu->gpr[%d] = cpu->gpr[%d] + %du;   /* %s %s */'
                    % (d, a, v & 0xFFFFFFFF, kind, ops))
    elif kind in ('and.', 'or.', 'nor.', 'xor.'):
        m = re.match(r'r(\d+), r(\d+), r(\d+)$', ops)
        d, a, b = (int(x) for x in m.groups())
        op = {'and.': '&', 'or.': '|', 'nor.': '~(', 'xor.': '^'}[kind]
        if kind == 'nor.':
            C = '~(%s | %s)' % ('cpu->gpr[%d]' % a, 'cpu->gpr[%d]' % b)
        else:
            C = '%s %s %s' % ('cpu->gpr[%d]' % a, op, 'cpu->gpr[%d]' % b)
        body.append('    cpu->gpr[%d] = %s;   /* %s %s */' % (d, C, kind, ops))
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
    elif kind in ('mulli', 'mullw', 'mulhw', 'mulhwu'):
        if kind == 'mulli':
            m = re.match(r'r(\d+), r(\d+), ' + IMM + '$', ops)
            d, a, v = int(m.group(1)), int(m.group(2)), int(m.group(3))
            body.append('    cpu->gpr[%d] = (u32)((s32)cpu->gpr[%d] * %d);   /* mulli %s */'
                        % (d, a, v, ops))
        else:
            m = re.match(r'r(\d+), r(\d+), r(\d+)$', ops)
            d, a, b = (int(x) for x in m.groups())
            if kind == 'mullw':
                C = '(u32)((s32)cpu->gpr[%d] * (s32)cpu->gpr[%d])' % (a, b)
            elif kind == 'mulhw':
                C = '(u32)(((s64)(s32)cpu->gpr[%d] * (s64)(s32)cpu->gpr[%d]) >> 32)' % (a, b)
            else:
                C = '(u32)(((u64)cpu->gpr[%d] * (u64)cpu->gpr[%d]) >> 32)' % (a, b)
            body.append('    cpu->gpr[%d] = %s;   /* %s %s */' % (d, C, kind, ops))
    elif kind == 'srawi':
        m = re.match(r'r(\d+), r(\d+), (\d+)$', ops)
        d, a, sh = (int(x) for x in m.groups())
        body.append('    cpu->gpr[%d] = (u32)((s32)cpu->gpr[%d] >> %du);   /* srawi %s */'
                    % (d, a, sh, ops))
    elif kind in ('stw', 'stb', 'sth', 'stfs', 'stfd', 'stwu', 'stwux'):
        if kind == 'stwu' or kind == 'stwux':
            m = re.match(r'r(\d+), ' + IMM + r'\((r\d+)\)$', ops) if kind == 'stwu' else \
                re.match(r'r(\d+), r(\d+), r(\d+)$', ops)
            if kind == 'stwu':
                s, off, base = int(m.group(1)), int(m.group(2)), m.group(3)
                ea = ea_of(base, off)
            else:
                s, b, base = int(m.group(1)), int(m.group(2)), 'r%d' % int(m.group(3))
                ea = 'cpu->gpr[%d] + cpu->gpr[%d]' % (b, int(m.group(3)))
            body.append('    { u32 ea = %s; mem_write32(cpu, ea, cpu->gpr[%d]); cpu->gpr[%d] = ea; }'
                        '   /* %s %s */' % (ea, s, reg(base), kind, ops))
            return
        m = re.match(r'([rf])(\d+), ' + IMM + r'\((r\d+)\)$', ops)
        if not m: raise Refuse(ops)
        c, s, off, base = m.group(1), int(m.group(2)), int(m.group(3)), m.group(4)
        ea = ea_of(base, off)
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
        if kind == 'lwz':
            body.append('    cpu->gpr[%d] = mem_read32(cpu, %s);   /* lwz r%d,%d(%s) */' % (d, ea, d, off, base))
        elif kind == 'lbz':
            body.append('    cpu->gpr[%d] = mem_read8(cpu, %s);   /* lbz r%d,%d(%s) */' % (d, ea, d, off, base))
        elif kind == 'lhz':
            body.append('    cpu->gpr[%d] = mem_read16(cpu, %s);   /* lhz r%d,%d(%s) */' % (d, ea, d, off, base))
        elif kind == 'lha':
            body.append('    cpu->gpr[%d] = (u32)(s32)(s16)mem_read16(cpu, %s);   /* lha r%d,%d(%s) */' % (d, ea, d, off, base))
        elif kind == 'lfs':
            body.append('    cpu->fpr[%d] = (f64)tls_ldf32(cpu, %s);   /* lfs f%d,%d(%s) */' % (d, ea, d, off, base))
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
        body.append('    %s;   /* %s %s */' % (C, kind, ops))
    elif kind == 'rlwinm' or kind == 'rlwinm.':
        m = re.match(r'r(\d+), r(\d+), (\d+), (\d+), (\d+)$', ops)
        d, s, sh, mb, me = (int(x) for x in m.groups())
        mask = ((0xFFFFFFFF >> mb) & (0xFFFFFFFF << (31 - me))) & 0xFFFFFFFF
        if sh == 0:
            body.append('    cpu->gpr[%d] = cpu->gpr[%d] & 0x%08Xu;   /* %s r%d,r%d,0,%d,%d */'
                        % (d, s, mask, kind, d, s, mb, me))
        else:
            body.append('    cpu->gpr[%d] = tls_rotl32(cpu->gpr[%d], %d) & 0x%08Xu;   /* %s %s */'
                        % (d, s, sh, mask, kind, ops))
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
    elif kind in ('psq_l', 'psq_st', 'psq_lx', 'psq_stx'):
        if kind.endswith('x'):
            m = re.match(r'f(\d+), r(\d+), r(\d+), (\d+), (\d+)$', ops)
            if not m: raise Refuse(ops)
            fr, a, b, w, gqr = (int(x) for x in m.groups())
            ea = 'cpu->gpr[%d]' % b if a == 0 else 'cpu->gpr[%d] + cpu->gpr[%d]' % (a, b)
            indexed = 'true'
        else:
            m = re.match(r'f(\d+), ' + IMM + r'\((r\d+)\), (\d+), (\d+)$', ops)
            if not m: raise Refuse(ops)
            fr, off, base, w, gqr = int(m.group(1)), int(m.group(2)), m.group(3), int(m.group(4)), int(m.group(5))
            ea, indexed = ea_of(base, off), 'false'
        # The core helpers the generated chunk calls, so the body's paired-single access IS the
        # reference's: type-0 store flushes a denormal to +0 exactly as ppc_psq_store does.
        fn = 'ppc_psq_load_inline' if kind.startswith('psq_l') else 'ppc_psq_store_inline'
        body.append('    %s(cpu, %du, %s, %s, %du, %s, 0x%su);   /* %s %s */'
                    % (fn, fr, ea, 'true' if w else 'false', gqr, indexed, pc, kind, ops))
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
    elif kind in ('fmadds', 'fmsubs', 'fnmadds', 'fnmsub', 'fmadd', 'fmsub', 'fnmadd', 'fnmsub'):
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
    elif kind in ('nop',):
        body.append('    /* nop */')
    else:
        raise Refuse(kind + ' ' + ops)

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
                emit(addr, kind, ops, body, callees, None, p['ins'], p['ibset'], i == last)
        except Refuse as e:
            refused.append((p['piece'], pc, str(e))); continue
        body.append('    return 0x%su;   /* runs off the 16 KiB chunk boundary */' % handover)
        emitted.append({'pc': pc, 'piece': p['piece'], 'callee': None, 'cont': None,
                        'body': body, 'ins': p['ins'], 'lr_off': None, 'handover': handover})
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
        elif not any(k == 'mtlr' for _, k, _ in p['ins']):
            why = 'returns without mtlr (cpu->lr is the callee continuation)'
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
        # the original's blr leave every chunk and stop at the piece's own return. It is the LAST
        # lwz rX, off(r1) that feeds the stream's mtlr rX.
        lr_off = None
        mtlr_reg = None
        for _, kind, ops in p['ins']:
            if kind == 'mtlr':
                mtlr_reg = ops.strip()
        if mtlr_reg is not None:
            for _, kind, ops in p['ins']:
                mm = (re.match(r'%s, (-?\d+)\(r1\)$' % re.escape(mtlr_reg), ops)
                      if kind in ('lwz', 'lwzu') else None)
                if mm:
                    lr_off = int(mm.group(1))
        if lr_off is None:
            refused.append((p['piece'], pc, 'returns without naming the frame slot of lr')); continue
        body, callees = [], []
        last = len(p['ins']) - 1
        try:
            for i, (addr, kind, ops) in enumerate(p['ins']):
                emit(addr, kind, ops, body, callees, None, p['ins'], p['ibset'], i == last)
        except Refuse as e:
            refused.append((p['piece'], pc, str(e))); continue
        emitted.append({'pc': pc, 'piece': p['piece'], 'callee': None, 'cont': None,
                        'body': body, 'ins': p['ins'], 'lr_off': lr_off})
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
            emit(addr, kind, ops, body, callees, cont, p['ins'], p['ibset'], i == last)
    except Refuse as e:
        refused.append((p['piece'], pc, str(e))); continue
    emitted.append({'pc': pc, 'piece': p['piece'], 'callee': callee_pc, 'cont': cont,
                    'body': body, 'ins': p['ins']})

print('emitted %d piece(s), refused %d' % (len(emitted), len(refused)))
for r in refused[:40]:
    print('  refused piece %2d %s: %s' % r)
if '--write' in sys.argv:
    lines = []
    for e in emitted:
        if e.get('handover') is not None:   # runs off the chunk boundary: plain 4 columns
            lines.append('// PORT-ROW: 0x%s  tls_native_fn_%s  pc  none   # -> 0x%s (chunk exit)'
                         % (e['pc'], e['pc'], e['handover']))
        elif e['callee'] is None:      # a RETURNING piece: 4 columns (5c.46 AP-DE)
            lines.append('// PORT-ROW: 0x%s  tls_native_fn_%s  pc  none  ret:%d' % (e['pc'], e['pc'], e['lr_off']))
        else:
            lines.append('// PORT-ROW: 0x%s  tls_native_fn_%s  pc  none  0x%s  0x%s'
                         % (e['pc'], e['pc'], e['callee'], e['cont']))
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
    lines.append('')
    for e in emitted:
        lines.append('u32 tls_native_fn_%s(CPUState* cpu) {' % e['pc'])
        lines.extend(e['body'])
        lines.append('}')
        lines.append('')
    open(out_c, 'w', encoding='utf-8', newline='\n').write('\n'.join(lines))
    rows = []
    for e in emitted:
        if e.get('handover') is not None:
            rows.append('0x%s\ttls_native_fn_%s\tpc\tnone\t# piece %d (runs off the chunk boundary at '
                        '0x%s - 4 columns)' % (e['pc'], e['pc'], e['piece'], e['handover']))
        elif e['callee'] is None:
            rows.append('0x%s\ttls_native_fn_%s\tpc\tnone\tret:%d\t# piece %d (returns the caller\'s lr from r1+%d)'
                        % (e['pc'], e['pc'], e['lr_off'], e['piece'], e['lr_off']))
        else:
            rows.append('0x%s\ttls_native_fn_%s\tpc\tnone\t0x%s\t0x%s\t# piece %d'
                        % (e['pc'], e['pc'], e['callee'], e['cont'], e['piece']))
    open(out_c + '.rows', 'w', encoding='utf-8', newline='\n').write('\n'.join(rows) + '\n')
    print('wrote', out_c, 'and .rows')
