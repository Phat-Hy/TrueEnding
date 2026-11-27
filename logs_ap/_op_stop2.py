# logs_ap/_op_stop2.py - what does each op handler store into out+4 (the walk's STOP flag)?
# The walker fn_8039CF8C: handler(state, out, cmd); if (*(out+4) != 0) the pass latches (state+0x8C=1),
# else it continues at *(out+0) = cmd + lens[op].  out+4 is therefore the "this command waits/ends the
# pass" flag.  For each handler this prints every store to 0x4(rX) and the four instructions above it,
# which is where the stored value is materialised (li rN,1 / li rN,0 / a load).
import sys
sys.path.insert(0, 'tools')
import dol_static as DS

OPS = [int(x, 0) for x in __import__('sys').argv[1:]] or list(range(0x0E))


def fn_size(addr):
    n = 0
    while n < 0x2000:
        if DS.u32(addr + n) == 0x4E800020:
            return n + 4
        n += 4
    return n


def text(addr):
    """crude: name the mnemonic families the dossier cares about"""
    w = DS.u32(addr)
    if w == 0x4E800020:
        return 'blr'
    op = w >> 26
    if op == 36:
        return 'stw r%d,0x%X(r%d)' % ((w >> 21) & 31, w & 0xFFFF, (w >> 16) & 31)
    if op == 32:
        return 'lwz r%d,0x%X(r%d)' % ((w >> 21) & 31, w & 0xFFFF, (w >> 16) & 31)
    if op == 14:
        rt, ra, si = (w >> 21) & 31, (w >> 16) & 31, w & 0xFFFF
        if si & 0x8000:
            si -= 0x10000
        return 'addi r%d,r%d,%d' % (rt, ra, si)
    if op == 15:
        return 'lis r%d,0x%X' % ((w >> 21) & 31, w & 0xFFFF)
    if op == 24:
        return 'ori r%d,r%d,0x%X' % ((w >> 21) & 31, (w >> 16) & 31, w & 0xFFFF)
    if op == 18:
        return 'b 0x%08X' % ((addr + (w & 0x3FFFFFC)) & 0xFFFFFFFF)
    if op == 16:
        return 'bc'
    if op == 11 or op == 10:
        return 'cmpwi r%d,%d' % ((w >> 16) & 31, w & 0xFFFF)
    if op == 12:
        return 'cmpw'
    if op == 46:
        return 'lmw'
    if op == 47:
        return 'stmw'
    if op == 37:
        return 'stwu r%d,0x%X(r%d)' % ((w >> 21) & 31, w & 0xFFFF, (w >> 16) & 31)
    if op == 40:
        return 'sth'
    if op == 38:
        return 'stb'
    if op == 31:
        return 'op31'
    if op == 21:
        return 'op21'
    if op == 52:
        return 'op52'
    return 'op%d' % op


for op in OPS:
    h = DS.u32(0x8074F0B0 + 0xC * op + 8)
    if h == 0 or h == 0xFFFFFFFF:
        continue
    n = fn_size(h)
    print('op %02X  handler %08X  size %X' % (op, h, n))
    for i in range(0, n, 4):
        t = text(h + i)
        if t.startswith('stw') and t.endswith('(r4)') is False and ',0x4(r' in t:
            for j in range(max(0, i - 16), i + 4, 4):
                print('    %08X  %s' % (h + j, text(h + j)))
            print('    ---')
