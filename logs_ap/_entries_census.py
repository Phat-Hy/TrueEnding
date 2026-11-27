# logs_ap/_entries_census.py - decode the scenario ENTRY table and answer: which entry can ever select
# container 0x0B (the scene's only phase-gated op-4 stepper)?
#
# Two dumps are needed and both exist:
#   logs_ap/keep/memdump_f2079_81642F90_2760.bin  = 140 entries * 0x48 (the entry table; scenarioData+0xE8)
#   logs_ap/keep/memdump_f2079_809A0000_10000.bin  = the STATIC id arrays the entries point into
# Entry: +0x24 = number of ids, +0x28 = POINTER to a u32 id array (0x809A09xx), +0x44 = mask word.
import struct, sys

ENT = 'logs_ap/keep/memdump_f2079_81642F90_2760.bin'
IDS = 'logs_ap/keep/memdump_f2079_809A0000_10000.bin'
IDS_BASE = 0x809A0000

ent = open(ENT, 'rb').read()
ids = open(IDS, 'rb').read()
print('entry table %d bytes = %d entries; id table %d bytes at %08X' %
      (len(ent), len(ent) // 0x48, len(ids), IDS_BASE))
w = lambda o: struct.unpack_from('>I', ent, o)[0]
g = lambda a: struct.unpack_from('>I', ids, a - IDS_BASE)[0]

rows = []
for i in range(len(ent) // 0x48):
    b = i * 0x48
    n = w(b + 0x24)
    ptr = w(b + 0x28)
    mask = w(b + 0x44)
    vals = []
    if 1 <= n <= 0x20 and IDS_BASE <= ptr and ptr - IDS_BASE + 4 * n <= len(ids):
        vals = [g(ptr + 4 * k) for k in range(n)]
    rows.append((i, n, mask, ptr, vals, b))

print('\nentry  n  mask      ids (resolved)                     first cell')
for i, n, mask, ptr, vals, b in rows:
    print('%3d   %2d  %08X  %-32s %08X' % (i, n, mask, ' '.join('%02X' % v for v in vals), ptr))

for want, label in ((0x0B, 'container 0x0B (op-4 stepper, gate var1(1000)>=26)'),
                    (0x17, 'container 0x17 (the phase-8 op-2 record)'),
                    (0x4F, 'container 0x4F (phase 9), 0x6F (phase 19)')):
    print('\nentries listing %s:' % label)
    found = False
    for i, n, mask, ptr, vals, b in rows:
        if want in vals:
            print('  entry %3d  ids=%s  mask=%08X' % (i, ['%02X' % v for v in vals], mask))
            found = True
    if not found:
        print('  (none)')

print('\nwhich entries list any of the five op-4 containers:')
for i, n, mask, ptr, vals, b in rows:
    hit = [v for v in vals if v in (0x0B, 0x1D, 0xDE, 0xE1, 0xE2)]
    if hit:
        print('  entry %3d  ids=%s  mask=%08X  -> %s' % (i, ['%02X' % v for v in vals], mask, ['%02X' % v for v in hit]))
