# logs_ap/_sc_ops.py - decode the live scene pool (dg004_01.sc, dumped by TLS_MEM_DUMP_BIN at f2 163)
# with the game's OWN tables: 228-entry {id, offset} container table, condition list at container+0x10
# (count +0xB0), command list at +0xD0 (count +0xCC), per-opcode record length 0x8074ED24 (from the DOL),
# per-opcode handler table 0x8074F0B0 (stride 0xC).  Answers: which containers exist, what each one waits
# for, and every scenario-command-2 record in the file with its literal arguments.
import struct, sys
sys.path.insert(0, 'tools')
import dol_static as DS

A = 'build/recomp/memdump_f2163_923C71E0_10000.bin'
B = 'build/recomp/memdump_f2163_923D71E0_C06C.bin'
pool = open(A, 'rb').read() + open(B, 'rb').read()
w = lambda o: struct.unpack_from('>I', pool, o)[0]

LENS = [DS.u32(0x8074ED24 + 4 * i) for i in range(0x6E)]
HAND = [(DS.u32(0x8074F0B0 + 0xC * i), DS.u32(0x8074F0B0 + 0xC * i + 4), DS.u32(0x8074F0B0 + 0xC * i + 8))
        for i in range(0x6E)]


def commands(off):
    n = w(off + 0xCC)
    p = off + 0xD0
    out = []
    for k in range(n):
        op = w(p)
        if op >= len(LENS) or LENS[op] == 0 or p + LENS[op] > len(pool):
            out.append((op, p, None))
            break
        out.append((op, p, [w(p + 4 * i) for i in range(LENS[op] // 4)]))
        p += LENS[op]
    return out


def conditions(off):
    n = w(off + 0xB0)
    return [[w(off + 0x10 + 0x14 * i + 4 * j) for j in range(5)] for i in range(n)]


if __name__ == '__main__':
    print('pool %d bytes; %d ops in the length table' % (len(pool), len(LENS)))
    pairs = [(w(0xC + 8 * i), w(0x10 + 8 * i)) for i in range(228)]
    print('containers: %d, id %d..%d' % (len(pairs), min(p[0] for p in pairs), max(p[0] for p in pairs)))
    hist = {}
    op2 = []
    for cid, off in pairs:
        cmds = commands(off)
        for k, (op, p, ws) in enumerate(cmds):
            hist[op] = hist.get(op, 0) + 1
            if op == 2 and ws:
                op2.append((cid, off, k, p, ws, conditions(off)))
    print('op histogram (op:count):', ' '.join('%02X:%d' % kv for kv in sorted(hist.items())))
    print('\nEVERY scenario-command-2 record in the file:')
    for cid, off, k, p, ws, cond in op2:
        print('  container %02X off %05X  cmd %d @%05X  %s   cond=%s' %
              (cid, off, k, p, ' '.join('%08X' % x for x in ws), cond))
    print('\nthe three containers the walker dispatched, plus the field script 0xD5:')
    offs = dict(pairs)
    for cid in (0x17, 0x4F, 0x6F, 0xD5, 0x03):
        off = offs.get(cid)
        if off is None:
            print('  %02X: not in the table' % cid)
            continue
        cmds = commands(off)
        print('  container %02X off %05X: %d cmd(s), cond=%s' % (cid, off, len(cmds), conditions(off)))
        for k, (op, p, ws) in enumerate(cmds):
            print('    %2d op=%2X @%05X %s  handler=%08X' %
                  (k, op, p, (' '.join('%08X' % x for x in ws) if ws else 'TRUNCATED'),
                   HAND[op][2] if op < len(HAND) else 0))
