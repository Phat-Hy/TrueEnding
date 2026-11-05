"""Compare two TLSGXCP2 captures frame by frame and, for the first differing frame, the FIFO bytes.

    python build/tlscap_diff.py <a.tlscap> <b.tlscap>
"""
import struct, sys, collections

def records(path):
    data = open(path, 'rb').read()
    assert data[:8] == b'TLSGXCP2', ('bad magic', data[:8])
    frame_from, frame_to = struct.unpack_from('<II', data, 8)
    out = collections.defaultdict(list)   # frame -> [payload, ...]
    cur = frame_from
    i = 16
    while i + 5 <= len(data):
        tag = data[i]
        (ln,) = struct.unpack_from('<I', data, i + 1)
        payload = data[i + 5:i + 5 + ln]
        i += 5 + ln
        if tag == 1 and len(payload) >= 4:
            cur = struct.unpack_from('<I', payload, 0)[0]
        elif tag == 3:
            out[cur].append(payload)
    return frame_from, frame_to, out

fa, ta, a = records(sys.argv[1])
fb, tb, b = records(sys.argv[2])
print('%s frames %d..%d, %d FIFO record(s)' % (sys.argv[1], fa, ta, sum(len(v) for v in a.values())))
print('%s frames %d..%d, %d FIFO record(s)' % (sys.argv[2], fb, tb, sum(len(v) for v in b.values())))
for f in sorted(set(a) | set(b)):
    pa = b''.join(a.get(f, []))
    pb = b''.join(b.get(f, []))
    same = pa == pb
    print('frame %d: %d vs %d bytes  %s' % (f, len(pa), len(pb), 'SAME' if same else 'DIFF'))
    if not same:
        n = min(len(pa), len(pb))
        first = next((k for k in range(n) if pa[k] != pb[k]), n)
        print('   first differing byte at %d (0x%X); context A=%s B=%s'
              % (first, first, pa[max(0, first-8):first+16].hex(),
                 pb[max(0, first-8):first+16].hex()))
        # command-level view: the GX opcode byte is at the head of each command, so report the
        # 32-byte region around the first difference and the byte offsets of any 0x61/0x40/0x98.
        print('   A[%d:%d] %s' % (first, first+32, pa[first:first+32].hex()))
        print('   B[%d:%d] %s' % (first, first+32, pb[first:first+32].hex()))
