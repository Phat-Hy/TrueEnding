"""aurora_fed_read.py - read the FIFO frames this host HANDS aurora, and find the draw that makes
it abort ("unhandled tcg src 21", 2026-11-19 eighteenth session).

WHY THIS EXISTS. `recomp/aurora_live_host.c` grew `TLS_AURORA_FED_DUMP=<dir>`: it writes each fed
FIFO frame to `<dir>/fed_<n>_f<frame>.bin` BEFORE calling the DLL, because the DLL's FATAL aborts
inside that call and nothing can be written afterwards. This tool walks those files with the same
grammar `tools/aurora_spike/streamwalk.py` uses (CP descriptors -> vertex sizes -> draw payloads),
keeps XF/BP state ACROSS frames (aurora's GX state is cumulative, and boot draws inherit it), and
prints:

  1. per fed frame: bytes, commands, draws, and whether the stream parses cleanly. A desync here is
     OUR tap's fault (the 9-byte 0x40 display-list call rule), not the guest's;
  2. the XF texgen table 0x1040..0x105F as aurora decodes it (`regs.cpp:xf_texgen`): proj/type/
     srcRow, with `src` = the enum shader.cpp switches on (rowToSrc[srcRow], or GX_MAX_TEXGENSRC=21
     when the register was never written with srcRow < 13 - that 21 is the FATAL's number);
  3. at every draw, the texcoords its TEV stages sample (BP 0x00 stage count, BP 0x28+i TREF) and
     which of them have no texgen - the first such draw is the abort, and the report ends there.

Usage:
    python tools/aurora_fed_read.py build/recomp/aurora_fed            # a TLS_AURORA_FED_DUMP dir
    python tools/aurora_fed_read.py build/recomp/gxcap/gxfifo.tlscap   # a recorded capture
"""
import argparse
import glob
import os
import re
import struct
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'aurora_spike'))
import streamwalk as sw  # noqa: E402

ROW_TO_SRC = ['POS', 'NRM', 'COLOR0', 'BINRM', 'TANGENT',
              'TEX0', 'TEX1', 'TEX2', 'TEX3', 'TEX4', 'TEX5', 'TEX6', 'TEX7']

TGEN_BASE = 0x1040          # XF texgen registers, one 32-bit word each
TGEN_LAST = 0x105F


def tgen_decode(v):
    """(proj, type, srcRow, srcName) exactly as lib/gx/regs.cpp:xf_texgen decodes it."""
    proj = (v >> 1) & 1
    tg_type = (v >> 4) & 7
    src_row = (v >> 7) & 0x1F
    if tg_type == 0:
        typ = 'MTX3x4' if proj else 'MTX2x4'
    elif tg_type == 1:
        typ = 'BUMP'
    elif tg_type in (2, 3):
        typ = 'SRTG'
    else:
        typ = 'type%d' % tg_type
    if tg_type in (2, 3):
        return proj, typ, src_row, ('COLOR0' if tg_type == 2 else 'COLOR1')
    if src_row < 13:
        return proj, typ, src_row, ROW_TO_SRC[src_row]
    # regs.cpp leaves tcg.src at its default (GX_MAX_TEXGENSRC = 21) in this case
    return proj, typ, src_row, 'MAX(21)'


class Walker:
    def __init__(self):
        self.st = sw.Stream()
        self.fmt = [[[0, 0, 0] for _ in range(21)] for _ in range(8)]
        self.base = [0] * 21
        self.stride = [0] * 21
        self.known = [False] * 21
        self.tgen = {}            # addr -> last value written
        self.tgen_at = {}         # addr -> (frame, offset)
        self.bp = {}              # reg -> last value (24 bit)
        self.draws = 0
        self.errors = []
        self.aborted = False
        self.offsets = []          # (offset, opcode) ring, for the pre-abort tail

    # -- CP (vertex descriptor / format), mirrored from streamwalk.Stream.apply_cp ----------
    def cp(self, reg, val):
        self.st.apply_cp(reg, val)
        if 0x70 <= reg <= 0x77:
            pass
        elif 0x90 <= reg <= 0x97:
            pass
        if 0x90 <= reg <= 0x97 or 0xA0 <= reg <= 0xBF:
            self._mirror(reg, val)

    def _mirror(self, reg, val):
        # keep our own base/stride tables in step with the Stream's (used only for assert output)
        if 0xB0 <= reg <= 0xBF:
            a = 9 + (reg - 0xB0)
            if a <= 20:
                self.stride[a] = val & 0xFF
        elif 0xA0 <= reg <= 0xAF:
            a = 9 + (reg - 0xA0)
            self.base[a] = val
            self.known[a] = True

    def sampled_coords(self):
        """Texcoords the TEV stages sample, from BP 0x00 (stage count) and 0x28+i (TREF)."""
        gen = self.bp.get(0x00, 0)
        stages = ((gen >> 10) & 0xF) + 1
        out = []
        for i in range(stages):
            tref = self.bp.get(0x28 + i, 0)
            texcoord = (tref >> 3) & 7
            enable = (tref >> 6) & 1
            if enable:
                out.append(texcoord)
        return stages, sorted(set(out))

    def walk(self, data, frame):
        i, n, cmds, draws = 0, len(data), 0, 0
        while i < n:
            cmds += 1
            cmd = data[i]
            self.offsets.append((i, cmd))
            if len(self.offsets) > 4096:
                del self.offsets[:2048]
            if cmd == 0x00:
                i += 1
            elif cmd == 0x08:
                if i + 6 > n:
                    self.errors.append('short CP at %d' % i); break
                self.cp(data[i + 1], struct.unpack_from('>I', data, i + 2)[0])
                i += 6
            elif cmd == 0x10:
                if i + 5 > n:
                    self.errors.append('short XF at %d' % i); break
                words = (data[i + 1] << 8 | data[i + 2]) + 1
                base = (data[i + 3] << 8 | data[i + 4]) * 4
                if i + 5 + words * 4 > n:
                    self.errors.append('truncated XF at %d (%d words)' % (i, words)); break
                for w in range(words):
                    addr = base + w * 4
                    val = struct.unpack_from('>I', data, i + 5 + w * 4)[0]
                    if TGEN_BASE <= addr <= TGEN_LAST:
                        self.tgen[addr] = val
                        self.tgen_at[addr] = (frame, i)
                i += 5 + words * 4
            elif cmd in (0x20, 0x28, 0x30, 0x38):
                i += 5
            elif cmd == 0x40:
                # the host's tap should have dropped these; seeing one means the tap ran behind
                self.errors.append('CALL_DL (0x40) at %d' % i)
                i += 9
            elif cmd in (0x44, 0x48):
                i += 1
            elif cmd == 0x61:
                if i + 5 > n:
                    self.errors.append('short BP at %d' % i); break
                word = struct.unpack_from('>I', data, i + 1)[0]
                self.bp[word >> 24] = word & 0xFFFFFF
                i += 5
            elif 0x80 <= cmd <= 0xBF:
                if i + 3 > n:
                    self.errors.append('short draw at %d' % i); break
                fmt = cmd & 7
                vcnt = struct.unpack_from('>H', data, i + 1)[0]
                vs = self.st.vtx_size(fmt)
                total = 3 + vcnt * vs
                if vs == 0 or i + total > n:
                    self.errors.append('draw desync at %d: fmt %d vcnt %d vtxsize %d' %
                                       (i, fmt, vcnt, vs))
                    return i, cmds, draws
                self.draws += 1
                draws += 1
                stages, coords = self.sampled_coords()
                bad = [c for c in coords if 0x1040 + c * 4 not in self.tgen or
                       tgen_decode(self.tgen[0x1040 + c * 4])[3] == 'MAX(21)']
                if bad:
                    print('  !! draw %d at fed-frame %d offset %d (fmt %d, %d verts) aborts aurora'
                          % (self.draws, frame, i, fmt, vcnt))
                    print('     TEV stages %d sample texcoords %s; no texgen makes %s'
                          % (stages, coords, bad))
                    for c in bad:
                        a = 0x1040 + c * 4
                        if a in self.tgen:
                            p, t, r, s = tgen_decode(self.tgen[a])
                            print('     XF 0x%04X = 0x%08X -> proj %d type %s srcRow %d src %s'
                                  % (a, self.tgen[a], p, t, r, s))
                        else:
                            print('     XF 0x%04X was NEVER WRITTEN -> src defaults to 21' % a)
                    print('     last 16 commands before the draw:')
                    self._tail(data, i, frame, ncmd=16)
                    self.aborted = True
                    return i, cmds, draws
                i += total
            else:
                self.errors.append('unknown opcode 0x%02X at %d' % (cmd, i))
                return i, cmds, draws
        return i, cmds, draws

    def _tail(self, data, end, frame, ncmd=16):
        """Print the last `ncmd` command starts that ran before `end` (tracked in self.offsets)."""
        tail = [(o, c) for o, c in self.offsets if o < end][-ncmd:]
        for o, c in tail:
            if c == 0x08 and o + 6 <= len(data):
                print('       @%6d CP  0x%02X = 0x%08X' % (o, data[o + 1],
                                                           struct.unpack_from('>I', data, o + 2)[0]))
            elif c == 0x10 and o + 5 <= len(data):
                words = (data[o + 1] << 8 | data[o + 2]) + 1
                base = (data[o + 3] << 8 | data[o + 4]) * 4
                print('       @%6d XF  0x%04X .. +%d word(s)' % (o, base, words))
            elif c == 0x61 and o + 5 <= len(data):
                word = struct.unpack_from('>I', data, o + 1)[0]
                print('       @%6d BP  0x%02X = 0x%06X' % (o, word >> 24, word & 0xFFFFFF))
            elif 0x80 <= c <= 0xBF:
                vcnt = struct.unpack_from('>H', data, o + 1)[0] if o + 3 <= len(data) else -1
                print('       @%6d DRAW opcode 0x%02X fmt %d vcnt %d' % (o, c, c & 7, vcnt))
            else:
                print('       @%6d opcode 0x%02X' % (o, c))

    def tgen_table(self):
        print('  XF texgen table (0x1040..0x105F), as aurora decodes it:')
        for c in range(8):
            a = 0x1040 + c * 4
            if a not in self.tgen:
                print('    tex%d XF 0x%04X  NEVER WRITTEN -> src MAX(21)' % (c, a))
                continue
            p, t, r, s = tgen_decode(self.tgen[a])
            fr, off = self.tgen_at[a]
            print('    tex%d XF 0x%04X = 0x%08X  proj %d type %-6s srcRow %2d src %-8s (last write frame %d)'
                  % (c, a, self.tgen[a], p, t, r, s, fr))


def load_capture(path):
    """Yield (frame, stream_bytes) from a TLSGXCP2 capture."""
    with open(path, 'rb') as f:
        data = f.read()
    if data[:8] != b'TLSGXCP2':
        raise SystemExit('not a capture: %r' % data[:8])
    pos = 16
    cur, chunks = None, []
    while pos + 5 <= len(data):
        tag = data[pos]
        ln = struct.unpack_from('<I', data, pos + 1)[0]
        payload = data[pos + 5:pos + 5 + ln]
        pos += 5 + ln
        if tag == 1:
            cur, chunks = struct.unpack_from('<I', payload)[0], []
        elif tag == 3:
            chunks.append(payload)
        elif tag == 2:
            yield cur, b''.join(chunks)
            cur, chunks = None, []


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('path', help='a TLS_AURORA_FED_DUMP directory or a .tlscap capture')
    ap.add_argument('--quiet', action='store_true')
    args = ap.parse_args()

    files = []
    if os.path.isdir(args.path):
        for p in sorted(glob.glob(os.path.join(args.path, 'fed_*.bin'))):
            m = re.search(r'fed_(\d+)_f(\d+)\.bin$', p)
            files.append((int(m.group(2)), int(m.group(1)), p))
        files = [(fr, idx, p) for fr, idx, p in sorted(files, key=lambda t: t[1])]
        it = [(fr, open(p, 'rb').read()) for fr, idx, p in files]
        print('%d fed frame(s) in %s' % (len(it), args.path))
    else:
        it = list(load_capture(args.path))
        print('%d recorded frame(s) in %s' % (len(it), args.path))

    w = Walker()
    for k, (frame, data) in enumerate(it):
        start = (w.draws, len(w.tgen))
        i, cmds, draws = w.walk(data, frame)
        if not args.quiet:
            print('  fed %2d frame %5d: %8d bytes, %5d cmds, %4d draw(s), walked %d/%d%s'
                  % (k, frame, len(data), cmds, draws, i, len(data),
                     '' if i == len(data) else '  <-- STOPPED'))
        if i != len(data) and w.errors:
            print('     %s' % w.errors[-1])
        if w.draws > start[0] and not args.quiet:
            print('     (%d new texgen write(s))' % (len(w.tgen) - start[1]))
        if w.aborted:
            break

    print('total draws walked: %d, parse errors: %d' % (w.draws, len(w.errors)))
    for e in w.errors[:8]:
        print('  ERROR %s' % e)
    w.tgen_table()
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
