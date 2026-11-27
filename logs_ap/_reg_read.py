# logs_ap/_reg_read.py - decode the loaded-script registry (an intrusive RB tree) from a memory dump window.
# 2026-11-28, session 46.
#
# Node layout, proved by 5z 27cn 59 from the walker's own search loop (fn_80399148):
#   +0x00 left      +0x04 right     +0x08 parent | colour (low bit = colour)
#   +0x0C key  = script id          +0x10 value = offset into the pool at state+0x64
# The tree object is the map header at state+0x80: +0x80 = root, +0x84 = leftmost, and the header address
# is the search's end sentinel, which is why the root's parent reads back as state+0x80 (0x815C1740 in the
# run where state = 0x815C16C0).
#
# usage:  python logs_ap/_reg_read.py <memdump.bin> [<root-hex>] [--all]
import struct, sys, re

def load(path):
    return open(path, 'rb').read()

def u32(b, o):
    return struct.unpack_from('>I', b, o)[0]

def window_base(path):
    m = re.search(r'memdump_f\d+_([0-9A-Fa-f]{8})_([0-9A-Fa-f]+)\.bin$', path)
    return (int(m.group(1), 16), int(m.group(2), 16)) if m else (0, len(load(path)))

def walk(b, base, root, max_nodes=4096):
    """DFS the tree from root, returning {key: (addr, value, left, right)} for nodes inside the window."""
    out = {}
    if not (base <= root < base + len(b)):
        return out
    stack = [root]
    seen = set()
    while stack:
        a = stack.pop()
        if a in seen or len(seen) > max_nodes:
            continue
        seen.add(a)
        if not (base <= a < base + len(b)):
            continue
        o = a - base
        key = u32(b, o + 0xC)
        val = u32(b, o + 0x10)
        left = u32(b, o)
        right = u32(b, o + 4)
        out[key] = (a, val, left, right)
        for c in (left, right):
            if c and base <= c < base + len(b):
                stack.append(c)
    return out

def scan(b, base):
    """Fallback: every 0x20-aligned node-shaped record whose key/value are plausible and whose links stay
    inside the heap.  Used only to show what a pure window scan would have said."""
    out = {}
    for o in range(0, len(b) - 0x14, 4):
        key = u32(b, o + 0xC)
        val = u32(b, o + 0x10)
        if not (1 <= key <= 0xFFFF) or val > 0x400000:
            continue
        left, right, par = u32(b, o), u32(b, o + 4), u32(b, o + 8) & 0xFFFFFFFE
        def ok(p):
            return p == 0 or 0x80000000 <= p < 0x82000000
        if not (ok(left) and ok(right) and ok(par)):
            continue
        out.setdefault(key, (base + o, val, left, right))
    return out

def main():
    path = sys.argv[1]
    root = int(sys.argv[2], 16) if len(sys.argv) > 2 and not sys.argv[2].startswith('--') else 0x80A6D060
    b = load(path)
    base, size = window_base(path)
    nodes = walk(b, base, root)
    mode = 'walk'
    if not nodes:
        nodes = scan(b, base)
        mode = 'scan'
    keys = sorted(nodes)
    print('%s  window %08X..%08X  mode=%s  nodes=%d' % (path, base, base + size, mode, len(nodes)))
    if not keys:
        return
    print('key range %d..%d  (0x%X..0x%X)' % (keys[0], keys[-1], keys[0], keys[-1]))
    missing = [k for k in range(keys[0], keys[-1] + 1) if k not in nodes]
    print('missing keys in range: %s' % (missing if len(missing) < 60 else '%d keys' % len(missing)))
    vals = [nodes[k][1] for k in keys]
    mono = all(vals[i] <= vals[i + 1] for i in range(len(vals) - 1))
    print('values monotone with key: %s' % mono)
    print()
    if '--all' in sys.argv:
        for k in keys:
            a, v, l, r = nodes[k]
            print('%08X key=%5d (0x%03X) value=%06X  left=%08X right=%08X' % (a, k, k, v, l, r))
    else:
        for k in keys:
            a, v, l, r = nodes[k]
            print('%5d -> %06X' % (k, v), end='   ')
            if k % 6 == 0:
                print()
        print()

if __name__ == '__main__':
    main()
