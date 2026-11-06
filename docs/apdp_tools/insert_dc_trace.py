"""Insert a frame-gated downcount trace at every label in a pc range (AP-DP diagnostic).

usage: python build/insert_dc_trace.py <file> <label-regex> <tag> <var> <lo> <hi> [frame_lo frame_hi]
Rewrites the file in place; the caller restores it from the backup afterwards.
"""
import re
import sys
import pathlib

path = pathlib.Path(sys.argv[1])
label_pat = re.compile(sys.argv[2])
tag = sys.argv[3]
var = sys.argv[4]
lo = int(sys.argv[5], 16)
hi = int(sys.argv[6], 16)
frame_lo, frame_hi = (int(sys.argv[7]), int(sys.argv[8])) if len(sys.argv) > 8 else (2049, 2051)

lines = path.read_text(encoding='utf-8').splitlines()
out = ['#include <stdio.h>', '#include <stdlib.h>', 'extern int g_runner_current_frame;']
n = 0
for line in lines:
    out.append(line)
    m = label_pat.match(line)
    if not m:
        continue
    pc = m.group(1)
    if not (lo <= int(pc, 16) <= hi):
        continue
    n += 1
    out.append('    if (getenv("TLS_DC_TRACE") && g_runner_current_frame >= %d && '
               'g_runner_current_frame <= %d) { printf("[%s] %s dc=%%lld\\n", '
               '(long long)%s->downcount); fflush(stdout); }'
               % (frame_lo, frame_hi, tag, pc, var))
path.write_text('\n'.join(out) + '\n', encoding='utf-8')
print('%s: inserted %d' % (tag, n))
