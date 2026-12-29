"""teamai_read.py - decode the TeamAIManager roster out of a runner snapshot.

Static background (2026-12-29, session 61; dossier 27cn 116):
  * op 0x23 fn_803A0D74 with command words (kind=w2, id=w3, field=w4) looks an entry
    up in TeamAIManager (*(0x8087FA00)) via fn_805B4D94: entry +0x23D == kind and
    *( *(entry+0x218) + 4 ) == id.  kbyte +0x23C is the TeamAI control kind (0 free /
    1 scripted); +0x23D is the lookup "kind" (3 = player/allies, 2 = enemy teams).
  * field w4 = 1 calls fn_805AE5EC: for kind 2 it is
        percent = (u32)(100.0 * counted / total)
    where total = byte entry+0x24C and an item (pointer at entry+0x250+4*i) is counted
    when (item+0x38 & 0x05) == 0.  That is the value the phase-17 trigger reads into
    local var[0x66] and waits to become 0.
  * entry 18 (+0x23D 2, id 6) is the 9-member enemy team 6; the console post-Event-414
    world has local[0x66] = 77 = 7/9 counted.

Usage:
    python tools/teamai_read.py <snap.bin> [--all]
"""
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from snap_mem import Snap  # noqa: E402

MGR_GLOBAL = 0x8087FA00
ENTRY_STRIDE = 0x37C


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        return 1
    s = Snap(sys.argv[1])
    show_all = '--all' in sys.argv
    show_items = '--items' in sys.argv
    mgr = s.u32(MGR_GLOBAL)
    if not mgr:
        print('TeamAIManager global 0x%08X is null' % MGR_GLOBAL)
        return 1
    count = s.u32(mgr + 0x48)
    arr = s.u32(mgr + 0x4C)
    print('snapshot f%d: TeamAIManager 0x%08X count %d array 0x%08X'
          % (s.frame, mgr, count, arr))
    print('%3s %10s %4s %4s %5s %5s %5s  %s' %
          ('idx', 'entry', 'ctl', 'key', 'id', 'total', 'alive', 'alive%'))
    for i in range(min(count, 64)):
        e = arr + i * ENTRY_STRIDE
        kctl = s.u8(e + 0x23C)
        key = s.u8(e + 0x23D)
        p218 = s.u32(e + 0x218)
        eid = s.u32(p218 + 4) if p218 else 0
        total = s.u8(e + 0x24C)
        if total > 16:
            total = 16
        flags = []
        items = []
        for j in range(total):
            it = s.u32(e + 0x250 + 4 * j)
            items.append(it)
            flags.append(s.u32(it + 0x38) if it else 0xFFFFFFFF)
        alive = sum(1 for f in flags if (f & 5) == 0)
        pct = (100 * alive) // total if total else 0
        if not show_all and key != 2 and key != 3:
            continue
        print('%3d %10s %4d %4d %5d %5d %5d  %3d  flags=[%s]' %
              (i, '0x%08X' % e, kctl, key, eid, total, alive, pct,
               ','.join('%02X' % f for f in flags)))
        if show_items:
            for j in range(total):
                it = items[j]
                if not it:
                    continue
                try:
                    pos = '%.1f,%.1f,%.1f,%.1f' % (s.f32(it + 0x614), s.f32(it + 0x618),
                                                   s.f32(it + 0x61C), s.f32(it + 0x620))
                except Exception:
                    pos = '?'
                print('      item %d @0x%08X flags=%02X mode=%d state=%d act=%d pos=(%s)'
                      % (j, it, flags[j], s.u32(it + 0x48), s.u32(it + 0x55C),
                         s.u32(it + 0x560), pos))
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
