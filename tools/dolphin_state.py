"""dolphin_state.py - read the emulated console's own memory out of a Dolphin savestate.

WHY THIS EXISTS.  Every Dolphin-side measurement before 2026-11-28 was either a screenshot or a log line:
the savestate is a complete image of the guest's RAM, so the same fields the recompiled port is probed for
(`*(0x8087F430)`, `world+0x54F0`, `var1(1000)`, the entry table, the scene pool) can be read at a moment the
port cannot reach -- e.g. a real fade-to-black map transition.

FORMAT (Dolphin `Source/Core/Core/State.h`, state version 192 / Dolphin 2609):
    StateHeaderLegacy   24 B : char game_id[6]; char rsvd1[2]; u32 lzo_size; char rsvd2[4]; f64 time
    StateHeaderVersion   8 B : u32 version_cookie (0xBAADBABE + STATE_VERSION); u32 version_string_length
    version_string       N B : e.g. "Dolphin 2609"
    StateExtendedBaseHeader 16 B : u16 header_version; u16 compression_type; u32 payload_offset;
                                   u64 uncompressed_size
    payload                  : while bytes_left: s32 compressed_len, then that many bytes of an LZ4 *block*
                               (Dolphin compresses the whole PointerWrap buffer with LZ4_compress_default,
                               so there is no frame magic -- it has to be decoded as a raw LZ4 block).

The decompressed buffer is the raw `DoState` stream.  MEM1 is located by a signature from the DOL itself
(text[1] at guest 0x800081C0).  MEM2 does NOT follow the 24 MB guest-visible MEM1 immediately: Dolphin's
Memory::DoState first writes the power-of-two allocation (32 MB for a retail Wii MEM1), then the 256 KB L1
cache, then two 4-byte PointerWrap markers (FakeVMEM is absent on Wii), so MEM2 begins 0x2040008 bytes after
the MEM1 allocation base.  See MEM2_STATE_GAP below and the 2026-12-27 note there.

usage:
    python tools/dolphin_state.py <state.sav> --summary
    python tools/dolphin_state.py <state.sav> --u32 0x8087F430 [0x...]...
    python tools/dolphin_state.py <state.sav> --read 0x90000000:0x40
    python tools/dolphin_state.py <state.sav> --str 0x80BD37E0
    python tools/dolphin_state.py <state.sav> --dump-mem1 mem1.bin [--dump-mem2 mem2.bin]
    python tools/dolphin_state.py <state.sav> --raw raw.bin        # keep the decompressed state
"""
import struct
import sys

DOL_PATH = 'orig/main.dol'
MEM1_SIZE = 0x1800000   # guest-visible Wii MEM1 = 24 MB
MEM2_SIZE = 0x4000000   # guest-visible Wii MEM2 = 64 MB
MEM1_BASE = 0x80000000
MEM2_BASE = 0x90000000
# Dolphin's Memory::DoState (Dolphin 2609 / state version 192, verified 2026-12-27):
#   p.DoArray(m_ram, GetRamSize());        GetRamSize() = next power of two = 32 MB
#   p.DoArray(m_l1_cache, 0x40000);
#   p.DoMarker("Memory RAM");              4 bytes
#   (FakeVMEM skipped on Wii)
#   p.DoMarker("Memory FakeVMEM");          4 bytes
#   p.DoArray(m_exram, 64 MB);
#   p.DoMarker("Memory EXRAM");
# The old `mem1_off + 24 MB` read every MEM2 guest address 0x840008 bytes too
# early, so an object at true guest address G was reported at G + 0x840008:
# the s01-s03 savestates have the scene pool at guest 0x91E02560 (raw 0x4dac2fe),
# and console_state6_clean/mem2.bin's first 64 bytes match raw 0x2fa9d9e, the true
# MEM2 start, while the old offset landed inside the extra 8 MB of m_ram.
MEM1_ALLOC_SIZE = 0x2000000
L1_CACHE_SIZE = 0x40000
MARKER_SIZE = 4
FAKE_VMEM_SIZE = 0x0     # Wii: no FakeVMEM in the state stream
MEM2_STATE_GAP = MEM1_ALLOC_SIZE + L1_CACHE_SIZE + 2 * MARKER_SIZE + FAKE_VMEM_SIZE


def lz4_block(src):
    """Decode one raw LZ4 block (no frame header)."""
    out = bytearray()
    i, n = 0, len(src)
    while i < n:
        token = src[i]
        i += 1
        lit = token >> 4
        if lit == 15:
            while True:
                b = src[i]
                i += 1
                lit += b
                if b != 255:
                    break
        if lit:
            out += src[i:i + lit]
            i += lit
        if i >= n:
            break
        off = src[i] | (src[i + 1] << 8)
        i += 2
        mlen = (token & 0xF) + 4
        if (token & 0xF) == 15:
            while True:
                b = src[i]
                i += 1
                mlen += b
                if b != 255:
                    break
        start = len(out) - off
        if off >= mlen:
            out += out[start:start + mlen]
        else:
            chunk = bytes(out[start:])
            while len(chunk) < mlen:
                chunk = chunk + chunk
            out += chunk[:mlen]
    return bytes(out)


class State:
    def __init__(self, path, verbose=False):
        d = open(path, 'rb').read()
        self.game_id = d[0:6].decode('latin-1')
        self.lzo_size = struct.unpack_from('<I', d, 8)[0]
        self.cookie, vlen = struct.unpack_from('<II', d, 24)
        self.version = d[32:32 + vlen].decode('latin-1')
        o = 32 + vlen
        self.header_version, self.compression_type, self.payload_offset = struct.unpack_from('<HHI', d, o)
        self.uncompressed_size = struct.unpack_from('<Q', d, o + 8)[0]
        pos = o + 16 + self.payload_offset
        if verbose:
            print('game_id=%s version=%r state_version=%d header_version=%d compression=%d raw=%d' %
                  (self.game_id, self.version, self.cookie - 0xBAADBABE, self.header_version,
                   self.compression_type, self.uncompressed_size))
        if self.compression_type == 1:
            out = bytearray()
            while len(out) < self.uncompressed_size:
                clen = struct.unpack_from('<i', d, pos)[0]
                pos += 4
                out += lz4_block(d[pos:pos + clen])
                pos += clen
            self.raw = bytes(out)
        else:
            self.raw = d[pos:pos + self.uncompressed_size]
        if verbose:
            print('decompressed %d bytes' % len(self.raw))
        self.mem1_off = self._find_mem1()
        self.mem2_off = self.mem1_off + MEM2_STATE_GAP
        if verbose:
            print('MEM1 at buffer 0x%X (guest 0x%08X), MEM2 at 0x%X (guest 0x%08X)' %
                  (self.mem1_off, MEM1_BASE, self.mem2_off, MEM2_BASE))

    def _find_mem1(self):
        dol = open(DOL_PATH, 'rb').read()
        pat = dol[0x2820:0x2820 + 256]          # text[1], guest 0x800081C0
        i = self.raw.find(pat)
        if i < 0:
            raise SystemExit('cannot locate MEM1: the DOL text[1] signature is not in the state')
        return i - 0x81C0

    def _off(self, addr, n):
        if MEM1_BASE <= addr < MEM1_BASE + MEM1_SIZE:
            o = self.mem1_off + (addr - MEM1_BASE)
        elif MEM2_BASE <= addr < MEM2_BASE + MEM2_SIZE:
            o = self.mem2_off + (addr - MEM2_BASE)
        else:
            raise ValueError('0x%08X is outside the emulated RAM' % addr)
        if o + n > len(self.raw):
            raise ValueError('0x%08X+%d runs past the state buffer' % (addr, n))
        return o

    def read(self, addr, n):
        o = self._off(addr, n)
        return self.raw[o:o + n]

    def u32(self, addr):
        return struct.unpack('>I', self.read(addr, 4))[0]

    def s32(self, addr):
        return struct.unpack('>i', self.read(addr, 4))[0]

    def f32(self, addr):
        return struct.unpack('>f', self.read(addr, 4))[0]

    def cstr(self, addr, n=64):
        return self.read(addr, n).split(b'\x00')[0].decode('latin-1', 'replace')

    def find(self, needle):
        """every RAM address whose bytes equal needle"""
        hits = []
        i = self.raw.find(needle)
        while i >= 0:
            if self.mem1_off <= i < self.mem1_off + MEM1_SIZE:
                hits.append(MEM1_BASE + i - self.mem1_off)
            elif self.mem2_off <= i < self.mem2_off + MEM2_SIZE:
                hits.append(MEM2_BASE + i - self.mem2_off)
            i = self.raw.find(needle, i + 1)
        return hits

    def summary(self):
        w = self.u32(0x8087F430)
        print('world manager *(0x8087F430) = 0x%08X' % w)
        if not (0x80000000 <= w < 0xA0000000):
            print('  (null - the world manager is not up yet)')
            return
        print('  world+0x54F0 transition flag = %d   (1 = start pending, 2 = reload pending, 0 = none)'
              % self.u32(w + 0x54F0))
        print('  world+0x5760 map state word  = 0x%08X' % self.u32(w + 0x5760))
        p = self.u32(w + 0x5620)
        print('  world+0x5620 pending block   = 0x%08X' % p)
        if 0x80000000 <= p < 0xA0000000:
            print('    +0x48=%d +0x4C=%d +0x54=%d +0x58=%d +0x5C=0x%08X +0x6C=0x%08X +0x70=0x%08X +0x74=%f'
                  % (self.u32(p + 0x48), self.u32(p + 0x4C), self.u32(p + 0x54), self.u32(p + 0x58),
                     self.u32(p + 0x5C), self.u32(p + 0x6C), self.u32(p + 0x70), self.f32(p + 0x74)))
        print('  var1(1000) phase = %d' % self.u32(w + 0x10E4 + 1000 * 4))
        print('  id     var0        var1')
        for i in (0, 5, 27, 28, 30, 35, 45, 46, 140, 290, 1000):
            print('  %-4d   %-10d  %d' % (i, self.u32(w + 0x50E4 + i * 4), self.u32(w + 0x10E4 + i * 4)))


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        return
    st = State(sys.argv[1], verbose=True)
    if '--raw' in sys.argv:
        out = sys.argv[sys.argv.index('--raw') + 1]
        open(out, 'wb').write(st.raw)
        print('wrote', out)
    if '--dump-mem1' in sys.argv:
        out = sys.argv[sys.argv.index('--dump-mem1') + 1]
        open(out, 'wb').write(st.raw[st.mem1_off:st.mem1_off + MEM1_SIZE])
        print('wrote', out)
    if '--dump-mem2' in sys.argv:
        out = sys.argv[sys.argv.index('--dump-mem2') + 1]
        open(out, 'wb').write(st.raw[st.mem2_off:st.mem2_off + MEM2_SIZE])
        print('wrote', out)
    if '--summary' in sys.argv or len(sys.argv) == 2:
        print()
        st.summary()
    if '--u32' in sys.argv:
        for a in sys.argv[sys.argv.index('--u32') + 1:]:
            if a.startswith('--'):
                break
            print('0x%08X = 0x%08X (%d)' % (int(a, 16), st.u32(int(a, 16)), st.u32(int(a, 16))))
    if '--read' in sys.argv:
        for spec in sys.argv[sys.argv.index('--read') + 1:]:
            if spec.startswith('--'):
                break
            a, n = spec.split(':')
            a, n = int(a, 16), int(n, 0)
            data = st.read(a, n)
            print('0x%08X (%d bytes):' % (a, n))
            for i in range(0, len(data), 16):
                print('  %08X  %s' % (a + i, data[i:i + 16].hex(' ')))
    if '--str' in sys.argv:
        for a in sys.argv[sys.argv.index('--str') + 1:]:
            if a.startswith('--'):
                break
            print('0x%08X = %r' % (int(a, 16), st.cstr(int(a, 16))))


if __name__ == '__main__':
    main()
