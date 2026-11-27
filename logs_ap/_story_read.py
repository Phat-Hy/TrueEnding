"""One-off: what the story-route observe run did, in positions."""
import collections
import re

ROW = re.compile(r"\[Nav\] f(\d+) p=\(([-\d.]+),[-\d.]+,([-\d.]+)\)")
pos = []
for line in open("logs_ap/nav_story1.log", errors="replace"):
    m = ROW.search(line)
    if m:
        pos.append((int(m.group(1)), (float(m.group(2)), float(m.group(3)))))

print("rows:", len(pos), "frames %d..%d" % (pos[0][0], pos[-1][0]))
buckets = collections.Counter(p for _, p in pos)
print("distinct positions:", len(buckets))
for p, n in buckets.most_common(5):
    fs = [f for f, q in pos if q == p]
    print("   (%7.1f,%8.1f)  %5d rows  f%d..f%d" % (p[0], p[1], n, fs[0], fs[-1]))
# where did it move at all?
moved = [(f, p) for f, p in pos if p != pos[-1][1]]
print("rows off the final position:", len(moved), "last at f%d" % (moved[-1][0] if moved else pos[0][0]))
