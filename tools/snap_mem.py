"""snap_mem.py - read guest memory out of a runner snapshot (TLS_SNAPSHOT_SAVE) offline.

Layout (recomp/host_runner.c, TLS_SNAP_VERSION 1 and 2):
    TlsSnapHeader  (32 bytes: magic, version, frame, cpu_size, ram_size, mem2_size,
                    locked_size, host_size/reserved)
    CPUState       (cpu_size)
    locked cache   (locked_size)
    MEM1           (ram_size, guest 0x80000000..)
    MEM2           (mem2_size, guest 0x90000000..)
    host state     (host_size, version 2 only; not reachable here)

So a snapshot can be decoded without launching the runner: TEAMAI values, world
locals, player/enemy fields, container scripts and object fields are all in MEM1/MEM2.
The in-run dumps (TLS_MEM_DUMP_BIN) are still the per-frame record; this is for
static-first work and for state that is always present (the TeamAI array, world flags).

Usage:
    python tools/snap_mem.py <snap.bin> read <hexaddr> <len> <outfile.bin>
    python tools/snap_mem.py <snap.bin> u32 <hexaddr> [count]
    python tools/snap_mem.py <snap.bin> info
"""
import struct
import sys


class Snap:
    def __init__(self, path):
        self.d = open(path, 'rb').read()
        self.magic, self.version, self.frame, self.cpu_size, self.ram_size, \
            self.mem2_size, self.locked_size, self.host_size = \
            struct.unpack_from('<8I', self.d, 0)
        if self.magic != 0x544C5353:
            raise SystemExit('%s: not a runner snapshot (magic %08X)' % (path, self.magic))
        self.m1 = 32 + self.cpu_size + self.locked_size
        self.m2 = self.m1 + self.ram_size

    def _off(self, addr):
        if 0x80000000 <= addr < 0x80000000 + self.ram_size:
            return self.m1 + (addr - 0x80000000)
        if 0x90000000 <= addr < 0x90000000 + self.mem2_size:
            return self.m2 + (addr - 0x90000000)
        raise SystemExit('0x%08X is not in MEM1/MEM2' % addr)

    def read(self, addr, n):
        o = self._off(addr)
        return self.d[o:o + n]

    def u32(self, addr):
        return struct.unpack_from('>I', self.read(addr, 4), 0)[0]

    def u8(self, addr):
        return self.read(addr, 1)[0]

    def f32(self, addr):
        return struct.unpack_from('>f', self.read(addr, 4), 0)[0]


def main():
    if len(sys.argv) < 3:
        print(__doc__)
        return 1
    s = Snap(sys.argv[1])
    cmd = sys.argv[2]
    if cmd == 'info':
        print('%s: version %d frame %d cpu %d locked %d MEM1 %d MEM2 %d host %d bytes'
              % (sys.argv[1], s.version, s.frame, s.cpu_size, s.locked_size,
                 s.ram_size, s.mem2_size, s.host_size))
    elif cmd == 'read':
        addr = int(sys.argv[3], 0)
        n = int(sys.argv[4], 0)
        open(sys.argv[5], 'wb').write(s.read(addr, n))
        print('wrote 0x%X bytes from 0x%08X to %s' % (n, addr, sys.argv[5]))
    elif cmd == 'u32':
        addr = int(sys.argv[3], 0)
        n = int(sys.argv[4], 0) if len(sys.argv) > 4 else 1
        print(' '.join('%08X' % s.u32(addr + 4 * i) for i in range(n)))
    else:
        print(__doc__)
        return 1
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
