"""Pixel diff of two PPMs: count, bounding box, per-16x16-cell map, and the biggest channel deltas.

    python build/ppm_diff.py <a.ppm> <b.ppm>
"""
import sys

def load(path):
    with open(path, 'rb') as f:
        data = f.read()
    # P6 <w> <h> <max>\n
    parts, i = [], 0
    while len(parts) < 4:
        while i < len(data) and data[i:i+1].isspace():
            i += 1
        if data[i:i+1] == b'#':
            while data[i:i+1] != b'\n':
                i += 1
            continue
        j = i
        while j < len(data) and not data[j:j+1].isspace():
            j += 1
        parts.append(data[i:j])
        i = j
    i += 1
    w, h = int(parts[1]), int(parts[2])
    return w, h, data[i:i + w * h * 3]

a, b = sys.argv[1], sys.argv[2]
wa, ha, da = load(a)
wb, hb, db = load(b)
print('%s %dx%d   %s %dx%d' % (a, wa, ha, b, wb, hb))
if (wa, ha) != (wb, hb) or len(da) != len(db):
    sys.exit('different sizes')
w, h = wa, ha
diff = 0
xmin, xmax, ymin, ymax = w, -1, h, -1
sum_abs = 0
cell = 16
cw, ch = (w + cell - 1) // cell, (h + cell - 1) // cell
cells = [[0] * cw for _ in range(ch)]
for y in range(h):
    row = y * w * 3
    for x in range(w):
        o = row + x * 3
        if da[o:o+3] != db[o:o+3]:
            d = abs(da[o]-db[o]) + abs(da[o+1]-db[o+1]) + abs(da[o+2]-db[o+2])
            sum_abs += d
            if d:
                diff += 1
                cells[y // cell][x // cell] += 1
                xmin, xmax = min(xmin, x), max(xmax, x)
                ymin, ymax = min(ymin, y), max(ymax, y)
print('differing pixels: %d of %d (%.3f %%), mean |d| over them %.1f'
      % (diff, w * h, 100.0 * diff / (w * h), (sum_abs / diff) if diff else 0.0))
if diff:
    print('bounding box: x %d..%d  y %d..%d' % (xmin, xmax, ymin, ymax))
    print('16x16 cells with the most differing pixels:')
    flat = [(cells[y][x], x, y) for y in range(ch) for x in range(cw)]
    flat.sort(reverse=True)
    for n, x, y in flat[:10]:
        print('   cell (%3d,%3d)  %5d px   screen x %4d..%4d  y %4d..%4d'
              % (x, y, n, x * cell, x * cell + cell - 1, y * cell, y * cell + cell - 1))
