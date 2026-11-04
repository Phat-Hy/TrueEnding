"""Emit native piece bodies STRAIGHT FROM --plan --asm, refusing any piece whose instruction stream
contains something the translator does not model. The point is that no instruction is ever re-typed by
hand: the body is a mechanical rendering of the line the recompiler emitted, and the manifest row comes
from the same parse."""
import re, sys

plan_path, out_c, prefix = sys.argv[1], sys.argv[2], sys.argv[3]

def parse(path):
    pieces, cur = {}, None
    for l in open(path, encoding='utf-8', errors='replace'):
        m = re.match(r'\s*piece (\d+): pc 0x([0-9A-F]{8}) \.\. 0x([0-9A-F]{8})  (.*)$', l)
        if m:
            cur = m.group(2)
            rest = m.group(4)
            pieces[cur] = {'piece': int(m.group(1)), 'spc': m.group(2), 'end': m.group(3),
                           'rest': rest, 'ins': [], 'inblock': 'in-block' in rest}
            continue
        m2 = re.match(r'\s{6}([0-9A-F]{8})  (\S+)\s*(.*)$', l)
        if m2 and cur is not None:
            pieces[cur]['ins'].append((m2.group(1), m2.group(2), m2.group(3).strip()))
        if l.strip().startswith('piece ') and cur and not m2:
            pass
    return pieces

IMM = r'(-?\d+)'
def reg(s): return int(s[1:])

class Refuse(Exception): pass

def emit(pc, kind, ops, body, callee, cont, ins_list):
    """Append C lines for one instruction. kind is the mnemonic."""
    if kind == 'li':
        m = re.match(r'r(\d+), ' + IMM + '$', ops)
        d, v = int(m.group(1)), int(m.group(2))
        body.append('    cpu->gpr[%d] = %du;   /* li r%d,%d */' % (d, v & 0xFFFFFFFF, d, v))
    elif kind == 'or' or kind == 'mr':
        m = re.match(r'r(\d+), r(\d+)(?:, r(\d+))?$', ops)
        d, a = int(m.group(1)), int(m.group(2))
        if m.group(3) is not None and int(m.group(3)) != a:
            raise Refuse(ops)
        if d != a:
            body.append('    cpu->gpr[%d] = cpu->gpr[%d];   /* %s %s */' % (d, a, kind, ops))
    elif kind == 'addi':
        m = re.match(r'r(\d+), r(\d+), ' + IMM + '$', ops)
        d, a, v = int(m.group(1)), int(m.group(2)), int(m.group(3))
        if a == 0:
            body.append('    cpu->gpr[%d] = %du;   /* addi r%d,0,%d */' % (d, v & 0xFFFFFFFF, d, v))
        else:
            body.append('    cpu->gpr[%d] = cpu->gpr[%d] + %du;   /* addi r%d,r%d,%d */' % (d, a, v, d, a, v))
    elif kind in ('stw', 'stb', 'stfs'):
        m = re.match(r'([rf])(\d+), ' + IMM + r'\((r\d+)\)$', ops)
        if not m: raise Refuse(ops)
        c, s, off, base = m.group(1), int(m.group(2)), int(m.group(3)), m.group(4)
        b = 0 if base == 'r0' else reg(base)
        ea = ('(u32)%d' % (off & 0xFFFFFFFF)) if b == 0 else ('cpu->gpr[%d] + %du' % (b, off & 0xFFFFFFFF))
        if kind == 'stw':
            body.append('    mem_write32(cpu, %s, cpu->gpr[%d]);   /* stw r%d,%d(%s) */' % (ea, s, s, off, base))
        elif kind == 'stb':
            body.append('    mem_write8(cpu, %s, (u8)cpu->gpr[%d]);   /* stb r%d,%d(%s) */' % (ea, s, s, off, base))
        else:
            body.append('    tls_stf32(cpu, %s, (f32)cpu->fpr[%d]);   /* stfs f%d,%d(%s) */' % (ea, s, s, off, base))
    elif kind in ('lwz', 'lbz', 'lfs', 'lha', 'lhz'):
        m = re.match(r'([rf])(\d+), ' + IMM + r'\((r\d+)\)$', ops)
        if not m: raise Refuse(ops)
        c, d, off, base = m.group(1), int(m.group(2)), int(m.group(3)), m.group(4)
        b = 0 if base == 'r0' else reg(base)
        ea = ('(u32)%d' % (off & 0xFFFFFFFF)) if b == 0 else ('cpu->gpr[%d] + %du' % (b, off & 0xFFFFFFFF))
        if kind == 'lwz':
            body.append('    cpu->gpr[%d] = mem_read32(cpu, %s);   /* lwz r%d,%d(%s) */' % (d, ea, d, off, base))
        elif kind == 'lbz':
            body.append('    cpu->gpr[%d] = mem_read8(cpu, %s);   /* lbz r%d,%d(%s) */' % (d, ea, d, off, base))
        elif kind == 'lhz':
            body.append('    cpu->gpr[%d] = mem_read16(cpu, %s);   /* lhz r%d,%d(%s) */' % (d, ea, d, off, base))
        elif kind == 'lha':
            body.append('    cpu->gpr[%d] = (u32)(s32)(s16)mem_read16(cpu, %s);   /* lha r%d,%d(%s) */' % (d, ea, d, off, base))
        else:
            body.append('    cpu->fpr[%d] = (f64)tls_ldf32(cpu, %s);   /* lfs f%d,%d(%s) */' % (d, ea, d, off, base))
    elif kind == 'rlwinm':
        m = re.match(r'r(\d+), r(\d+), (\d+), (\d+), (\d+)$', ops)
        d, s, sh, mb, me = (int(x) for x in m.groups())
        if sh != 0: raise Refuse(ops)
        mask = ((0xFFFFFFFF >> mb) & (0xFFFFFFFF << (31 - me))) & 0xFFFFFFFF
        body.append('    cpu->gpr[%d] = cpu->gpr[%d] & 0x%08Xu;   /* rlwinm r%d,r%d,0,%d,%d */' % (d, s, mask, d, s, mb, me))
    elif kind == 'bl':
        m = re.match(r'0x([0-9A-F]{8})$', ops)
        callee.append(m.group(1))
        body.append('    cpu->lr = 0x%su;' % cont)
        body.append('    return 0x%su;' % callee[-1])
    elif kind in ('nop',):
        body.append('    /* nop */')
    else:
        raise Refuse(kind + ' ' + ops)

pieces = parse(plan_path)
emitted, refused = [], []
for pc, p in sorted(pieces.items(), key=lambda kv: kv[1]['piece']):
    rest = p['rest']
    m = re.match(r'call 0x([0-9A-F]{8}), continuation 0x([0-9A-F]{8})', rest)
    if not m or p['inblock']:
        refused.append((p['piece'], pc, 'not a plain cross-chunk call')); continue
    callee_pc, cont = m.group(1), m.group(2)
    if not p['ins'] or p['ins'][-1][1] != 'bl':
        refused.append((p['piece'], pc, 'does not end in bl')); continue
    body, callees = [], []
    try:
        for addr, kind, ops in p['ins']:
            emit(pc, kind, ops, body, callees, cont, p['ins'])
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
        lines.append('// PORT-ROW: 0x%s  tls_native_fn_%s  pc  none  0x%s  0x%s' % (e['pc'], e['pc'], e['callee'], e['cont']))
    lines.append('#include <string.h>')
    lines.append('#include "cpu/cpu.h"')
    lines.append('')
    lines.append('static f32 tls_f32_of(u32 bits) { f32 v; memcpy(&v, &bits, sizeof(v)); return v; }')
    lines.append('static u32 tls_f32_bits(f32 v) { u32 b; memcpy(&b, &v, sizeof(b)); return b; }')
    lines.append('static f32 tls_ldf32(CPUState* cpu, u32 ea) { return tls_f32_of(mem_read32(cpu, ea)); }')
    lines.append('static void tls_stf32(CPUState* cpu, u32 ea, f32 v) { mem_write32(cpu, ea, tls_f32_bits(v)); }')
    lines.append('')
    for e in emitted:
        lines.append('u32 tls_native_fn_%s(CPUState* cpu) {' % e['pc'])
        lines.extend(e['body'])
        lines.append('}')
        lines.append('')
    open(out_c, 'w', encoding='utf-8', newline='\n').write('\n'.join(lines))
    rows = []
    for e in emitted:
        rows.append('0x%s\ttls_native_fn_%s\tpc\tnone\t0x%s\t0x%s\t# piece %d' % (e['pc'], e['pc'], e['callee'], e['cont'], e['piece']))
    open(out_c + '.rows', 'w', encoding='utf-8', newline='\n').write('\n'.join(rows) + '\n')
    print('wrote', out_c, 'and .rows')
