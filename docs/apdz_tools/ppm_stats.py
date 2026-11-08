r"""Mean luma / bright fraction of a P6 PPM, EXACTLY as tools/invariant.ps1 Get-PpmStats does it
(the same 0.299/0.587/0.114 weights, the same 64-pixel stride, the same bright>250 test), so a shot
taken by any harness is comparable with the gate's recorded luma numbers.

    python docs\apdz_tools\ppm_stats.py <a.ppm> [<b.ppm> ...]

Written in AP-EK because the gate reports a luma for every shot it compares and nothing else in the
tree printed that number for a PPM on disk, which left a bisect's pictures unreadable without a hash.
"""
import sys


def stats(path):
    b = open(path, 'rb').read()
    if len(b) < 32 or b[0] != 0x50 or b[1] != 0x36:
        return None
    nl = 0
    data_start = -1
    for k, v in enumerate(b):
        if v == 10:
            nl += 1
            if nl == 3:
                data_start = k + 1
                break
    if data_start < 0:
        return None
    head = b[:min(data_start, 64)].decode('latin-1')
    parts = head.split()
    w, h = int(parts[1]), int(parts[2])
    pixels = w * h
    if data_start + pixels * 3 > len(b):
        return None
    s = 0.0
    n = 0
    bright = 0
    for p in range(0, pixels, 64):
        o = data_start + p * 3
        l = 0.299 * b[o] + 0.587 * b[o + 1] + 0.114 * b[o + 2]
        s += l
        if l > 250:
            bright += 1
        n += 1
    return w, h, s / n, bright / n


for a in sys.argv[1:]:
    r = stats(a)
    if r is None:
        print('%-52s NOT A P6 PPM' % a)
    else:
        print('%-52s %dx%d  luma %.2f  bright>250 %.4f' % (a, r[0], r[1], r[2], r[3]))
