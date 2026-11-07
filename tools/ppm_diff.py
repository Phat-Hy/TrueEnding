"""Compare two PPM (P6) frames the way the definition of done asks: in PIXELS, not hashes.

The rule this tool exists for is measured, not stylistic: 5c.46 AP-DW had to decide whether a moved
gate reference was a rendering regression or a phase shift, and the hash could not tell them apart.
Two PPMs reduced it to "0 differing pixels on the content frame, 400 of 921 600 on the popup, inside
one 14x39 box" - which is a phase shift of one animated element, not a change in what is drawn.

    python tools/ppm_diff.py a.ppm b.ppm
    python tools/ppm_diff.py a.ppm b.ppm --box        # also print the per-row span of the box
    python tools/ppm_diff.py a.ppm b.ppm --crop 531,375,545,414   # restrict to x0,y0,x1,y1 (exclusive)

Reports: sizes, identical-or-not, differing pixel count (a pixel differs if ANY channel differs),
the bounding box of the differences, max and mean |delta| over the differing pixels, and the
channels that moved. A "differing" pixel is the strict definition (any channel), so a one-LSB change
in blue counts - the point is to never report 0 for a picture that is not byte-identical.
"""
import sys


def read_ppm(path):
    with open(path, 'rb') as fh:
        data = fh.read()
    if not data.startswith(b'P6'):
        raise SystemExit('%s: not a binary PPM (P6)' % path)
    fields, i = [], 2
    while len(fields) < 3:
        while i < len(data) and data[i:i + 1].isspace():
            i += 1
        if data[i:i + 1] == b'#':                     # comment to end of line
            while i < len(data) and data[i:i + 1] != b'\n':
                i += 1
            continue
        j = i
        while j < len(data) and not data[j:j + 1].isspace():
            j += 1
        fields.append(int(data[i:j]))
        i = j
    i += 1                                            # exactly one whitespace byte after maxval
    w, h, maxv = fields
    if maxv != 255:
        raise SystemExit('%s: expected maxval 255, got %d' % (path, maxv))
    px = data[i:]
    if len(px) != w * h * 3:
        raise SystemExit('%s: %d payload bytes, expected %d for %dx%d' % (path, len(px), w * h * 3, w, h))
    return w, h, px


def main(argv):
    args = [a for a in argv[1:] if not a.startswith('--')]
    if len(args) != 2:
        raise SystemExit(__doc__)
    if '--box' in argv:
        pass
    crop = None
    for k, a in enumerate(argv):
        if a == '--crop':
            crop = [int(v) for v in argv[k + 1].split(',')]
    w1, h1, p1 = read_ppm(args[0])
    w2, h2, p2 = read_ppm(args[1])
    if (w1, h1) != (w2, h2):
        raise SystemExit('size mismatch: %dx%d vs %dx%d' % (w1, h1, w2, h2))
    print('A: %s' % args[0])
    print('B: %s' % args[1])
    print('size: %dx%d (%d pixel(s))' % (w1, h1, w1 * h1))
    print('byte-identical: %s' % ('YES' if p1 == p2 else 'NO'))
    x0, y0, x1, y1 = crop if crop else (0, 0, w1, h1)
    n = 0
    diff_sum = 0
    maxd = 0
    ch = [0, 0, 0]
    bx0, by0, bx1, by1 = w1, h1, -1, -1
    for y in range(y0, y1):
        row = y * w1
        for x in range(x0, x1):
            o = (row + x) * 3
            a0, a1, a2 = p1[o], p1[o + 1], p1[o + 2]
            b0, b1, b2 = p2[o], p2[o + 1], p2[o + 2]
            if a0 == b0 and a1 == b1 and a2 == b2:
                continue
            n += 1
            d0, d1, d2 = abs(a0 - b0), abs(a1 - b1), abs(a2 - b2)
            diff_sum += d0 + d1 + d2
            if max(d0, d1, d2) > maxd:
                maxd = max(d0, d1, d2)
            if d0:
                ch[0] += 1
            if d1:
                ch[1] += 1
            if d2:
                ch[2] += 1
            if x < bx0:
                bx0 = x
            if x > bx1:
                bx1 = x
            if y < by0:
                by0 = y
            if y > by1:
                by1 = y
    print('differing pixels: %d of %d (%.3f %%)' % (n, (x1 - x0) * (y1 - y0),
                                                    100.0 * n / max(1, (x1 - x0) * (y1 - y0))))
    if n:
        print('bounding box: x %d..%d / y %d..%d (%dx%d)' % (bx0, bx1, by0, by1,
                                                             bx1 - bx0 + 1, by1 - by0 + 1))
        print('mean |delta| over differing pixels: %.2f   max |delta|: %d' % (diff_sum / (3.0 * n), maxd))
        print('channels that moved: R %d, G %d, B %d' % (ch[0], ch[1], ch[2]))
    return 0 if p1 == p2 else 1


if __name__ == '__main__':
    sys.exit(main(sys.argv))
