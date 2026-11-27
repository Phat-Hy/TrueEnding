"""logs_ap/_evid_scan.py - READ THE EVENT OBJECT'S FIELDS AT THE 0x19D SITE (2026-11-27, 5z 27cn 50)

`_probe_evid.ps1` dumps 0x400 bytes of the object at 0x8053ED50 entry (r3), which is `this` when
0x8053EDE4 compares `this+0x190` with 413.  Guest memory is BIG-endian.  This prints the words around the
fields the site touches - `this+0x190` (the id), `this+0x098` (r4/r5's source at 0x8053EDEC), `this+0x1EC`
(loaded at 0x8053EE4C) and `this+0x280` - and says whether the id is 413.

Usage: python logs_ap/_evid_scan.py logs_ap/nav_evid1.log
"""
import glob
import os
import re
import struct
import sys

log = sys.argv[1] if len(sys.argv) > 1 else "logs_ap/nav_evid1.log"

files = sorted(glob.glob("build/recomp/atpc_8053ED50_*.bin"))
print("dumps: %d" % len(files))
if not files:
    sys.exit(2)

blob = open(files[0], "rb").read()
print("file %s, %d bytes (guest memory, big-endian)" % (os.path.basename(files[0]), len(blob)))


def u32(off):
    return struct.unpack(">I", blob[off:off + 4])[0]


def f32(off):
    return struct.unpack(">f", blob[off:off + 4])[0]


fields = [
    ("this+0x190  event id (cmp 413 / 0x19D)", 0x190),
    ("this+0x194", 0x194),
    ("this+0x098  -> r4/r5 at 0x8053EDEC", 0x098),
    ("this+0x1EC  -> loaded at 0x8053EE4C", 0x1EC),
    ("this+0x280  -> loaded at 0x8053EE94", 0x280),
    ("this+0x1F0  -> stored 0 at 0x8053EEA8", 0x1F0),
]
for name, off in fields:
    if off + 4 <= len(blob):
        print("  %-46s 0x%08X  (%d)" % (name, u32(off), u32(off)))

if 0x190 + 4 <= len(blob):
    eid = u32(0x190)
    print()
    if eid == 413:
        print("=> this+0x190 == 413 (0x19D): the field IS on the 0x19D branch, so 0x80483714 is SKIPPED.")
    else:
        print("=> this+0x190 == %d (0x%X), NOT 413: the 0x19D branch is not taken and 0x80483714 runs."
              % (eid, eid))
