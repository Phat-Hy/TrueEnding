# logs_ap/_dolphin_state.py - decompress a Dolphin savestate (State.cpp: LZ4 blocks, [s32 len] each)
# and locate the emulated RAM images inside it, so the console's own values can be read at a moment the
# port cannot reach (here: a fade-to-black map transition).
#
# Format (Source/Core/Core/State.h, 2026 master):
#   StateHeaderLegacy  24 B : game_id[6], rsvd[2], u32 lzo_size, rsvd[4], f64 time
#   StateHeaderVersion  8 B : u32 version_cookie (0xBAADBABE + STATE_VERSION), u32 version_string_length
#   version_string     N B  : e.g. "Dolphin 2609"
#   StateExtendedBaseHeader 16 B : u16 header_version, u16 compression_type, u32 payload_offset,
#                                  u64 uncompressed_size
#   payload                 : while bytes_left: s32 compressed_len, then that many LZ4-block bytes
import struct, sys, os

SRC = sys.argv[1] if len(sys.argv) > 1 else r'logs_ap\keep\dolphin_SLSEXJ_s01.sav'
OUT = sys.argv[2] if len(sys.argv) > 2 else r'logs_ap\keep\dolphin_state_raw.bin'


def lz4_block(src):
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
            # overlapping run: replicate with doubling
            chunk = bytes(out[start:])
            while len(chunk) < mlen:
                chunk = (chunk + chunk)[:max(mlen, len(chunk) * 2)]
            out += chunk[:mlen]
    return bytes(out)


def main():
    d = open(SRC, 'rb').read()
    game_id = d[0:6].decode('latin-1')
    lzo = struct.unpack_from('<I', d, 8)[0]
    cookie, vlen = struct.unpack_from('<II', d, 24)
    vs = d[32:32 + vlen].decode('latin-1')
    hdr_ver, comp, payload_off = struct.unpack_from('<HHI', d, 32 + vlen)
    raw_size = struct.unpack_from('<Q', d, 32 + vlen + 8)[0]
    print('game_id=%s lzo_size=%d cookie=0x%08X (%d) version=%r' % (game_id, lzo, cookie, cookie - 0xBAADBABE, vs))
    print('header_version=%d compression_type=%d payload_offset=%d uncompressed_size=%d' %
          (hdr_ver, comp, payload_off, raw_size))
    pos = 32 + vlen + 16 + payload_off
    out = bytearray()
    while len(out) < raw_size:
        clen = struct.unpack_from('<i', d, pos)[0]
        pos += 4
        blk = lz4_block(d[pos:pos + clen])
        pos += clen
        out += blk
    print('decompressed %d bytes (expected %d) in %d block(s)' % (len(out), raw_size, 0))
    open(OUT, 'wb').write(out)
    print('wrote', OUT)

    # locate MEM1 by the DOL's own text[1] first bytes (guest 0x800081C0)
    dol = open(r'orig\main.dol', 'rb').read()
    pat = dol[0x2820:0x2820 + 256]
    hits = [i for i in range(len(out)) if out.startswith(pat, i)]
    print('MEM1 text1 hit offsets:', [hex(h) for h in hits[:4]])
    if hits:
        mem1 = hits[0] - 0x81C0
        print('=> MEM1 base (guest 0x80000000) at buffer offset 0x%X' % mem1)
        print('   MEM1 end 0x%X ; buffer size 0x%X' % (mem1 + 0x1800000, len(out)))
        # sanity: MEM2 usually follows; test MEM1+0x1800000 for a plausible MEM2 start by looking for
        # the scene-file header 00000006 000000E4 000000E4
        for cand in range(mem1 + 0x1800000, min(len(out) - 0x20, mem1 + 0x1800000 + 0x100000), 4):
            if out[cand:cand + 12] == b'\x00\x00\x00\x06\x00\x00\x00\xe4\x00\x00\x00\xe4':
                print('   scene pool header at buffer 0x%X (MEM2 guest 0x%08X if MEM2 starts 0x%X)' %
                      (cand, 0x90000000 + (cand - (mem1 + 0x1800000)), cand - (mem1 + 0x1800000)))
                break


if __name__ == '__main__':
    main()
