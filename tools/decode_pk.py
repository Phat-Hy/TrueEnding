# tools/decode_pk.py - decode an .pk/.pkh pack pair with the game's OWN decompressor (Nintendo LZ10/LZ11).
# 2026-11-28, session 46.
#
# WHY THIS EXISTS.  5z 27cn 53.8 recorded that "every .pk blob is LZ behind [u8 0x11][u24 size]" but that
# "the payload is not the 8-flag LZSS family", after a brute force over flag polarity x bit order x nibble
# conventions x length base 2..4 x displacement base 0..2 decoded none of the four chnkdata blobs.  The
# decompressor is in the DOL after all: fn_806255E0, which the runner symbolises as CXUncompressLZ, and its
# eight instructions of header decode plus the three length forms at .L_80625670/.L_80625688/.L_806256B0 are
# Nintendo's LZ10/LZ11 -- the type byte's LOW NIBBLE selects the length encoding (0 = LZ10's 4-bit length,
# non-zero = LZ11's nibble-extended length with bases 0x11 and 0x111), and the match length is
# (code + 3) / (code + 0x11) / (code + 0x111) against a displacement of 1 using a flag bit per token.
# The brute force never tried this family, so this is where the archive path stopped.
#
# usage:
#   python tools/decode_pk.py <pack.pkh> [--pk <pack.pk>] [--list] [--grep <regex>] [--extract <n>]
import struct, sys, os, re

def read_pkh(path):
    d = open(path, 'rb').read()
    count = struct.unpack_from('>I', d, 0)[0]
    recs = []
    for i in range(count):
        off = 4 + i * 16
        if off + 16 > len(d):
            break
        recs.append(struct.unpack_from('>4I', d, off))
    return recs

def lz10(src, pos, out_size):
    dst = bytearray()
    mask = 0
    flags = 0
    while len(dst) < out_size:
        if mask == 0:
            flags = src[pos]; pos += 1; mask = 0x80
        if flags & mask:
            b0 = src[pos]; b1 = src[pos + 1] if pos + 1 < len(src) else 0
            n = (b0 >> 4) + 3
            disp = (((b0 & 0xF) << 8) | b1) + 1
            pos += 2
            for _ in range(n):
                dst.append(dst[-disp])
        else:
            dst.append(src[pos]); pos += 1
        mask >>= 1
    return bytes(dst), pos

def lz11(src, pos, out_size):
    dst = bytearray()
    mask = 0
    flags = 0
    while len(dst) < out_size:
        if mask == 0:
            flags = src[pos]; pos += 1; mask = 0x80
        if flags & mask:
            b0 = src[pos]
            code = b0 >> 4
            if code == 0:
                n = ((b0 & 0xF) << 4) | (src[pos + 1] >> 4)
                n += 0x11
                disp = ((src[pos + 1] & 0xF) << 8) | src[pos + 2]
                pos += 3
            elif code == 1:
                n = ((b0 & 0xF) << 12) | (src[pos + 1] << 4) | (src[pos + 2] >> 4)
                n += 0x111
                disp = ((src[pos + 2] & 0xF) << 8) | src[pos + 3]
                pos += 4
            else:
                n = code + 1
                disp = ((b0 & 0xF) << 8) | src[pos + 1]
                pos += 2
            disp += 1
            if disp > len(dst):
                raise ValueError('bad displacement %d at dst %d' % (disp, len(dst)))
            for _ in range(n):
                dst.append(dst[-disp])
        else:
            dst.append(src[pos]); pos += 1
        mask >>= 1
    return bytes(dst), pos

def decode_blob(blob):
    """Header: [u8 type][u24 size].  type low nibble 0 -> LZ10, non-zero -> LZ11.  Returns (data, kind)."""
    if len(blob) < 4:
        return None, 'short'
    typ = blob[0]
    size_be = struct.unpack_from('>I', blob, 0)[0] & 0x00FFFFFF
    # The size after the type byte is a LITTLE-ENDIAN u24: record 0 of na000_00 reads 11 e8 2e 00 and the
    # .pkh's own uncompressedSize is 0x2EE8 = 12008.  (Read big-endian it is 15 216 128, which is how
    # 5z 27cn 53.8's "exact on all 8 records tested" size check can still have used the .pkh field.)
    size_le = blob[1] | (blob[2] << 8) | (blob[3] << 16)
    kind = 'lz10' if (typ & 0xF) == 0 else 'lz11'
    fn = lz10 if kind == 'lz10' else lz11
    for size in (size_be, size_le):
        if size == 0 or size > 64 * 1024 * 1024:
            continue
        try:
            data, used = fn(blob, 4, size)
            return data, '%s size=%d used=%d' % (kind, size, used)
        except Exception:
            continue
    # size-less attempt: decode until the stream stops making sense
    return None, 'undecodable (type=0x%02X be=%d le=%d)' % (typ, size_be, size_le)

def main():
    if len(sys.argv) < 2:
        print(__doc__); return
    pkh = sys.argv[1]
    pk = None
    if '--pk' in sys.argv:
        pk = sys.argv[sys.argv.index('--pk') + 1]
    if not pk:
        pk = pkh[:-4] + '.pk' if pkh.lower().endswith('.pkh') else pkh + '.pk'
    recs = read_pkh(pkh)
    print('%s: %d record(s); archive %s (%d bytes)' % (pkh, len(recs), pk, os.path.getsize(pk)))
    pkd = open(pk, 'rb').read()
    ok = 0
    sizes = 0
    for i, (uoff, aoff, usize, ssize) in enumerate(recs):
        blob = pkd[aoff:aoff + ssize]
        data, info = decode_blob(blob)
        if data is not None:
            ok += 1
            sizes += len(data)
            if '--list' in sys.argv:
                head = data[:16]
                print('%3d uoff=%08X aoff=%08X usize=%08X ssize=%08X -> %s  head=%s' %
                      (i, uoff, aoff, usize, ssize, info, head.hex()))
            if '--grep' in sys.argv:
                pat = sys.argv[sys.argv.index('--grep') + 1].encode()
                if pat.lower() in data.lower():
                    print('%3d MATCH %s  head=%s' % (i, info, data[:48].hex()))
            if '--extract' in sys.argv and int(sys.argv[sys.argv.index('--extract') + 1]) == i:
                out = 'build/recomp/pk_%d_uoff%08X.bin' % (i, uoff)
                open(out, 'wb').write(data)
                print('wrote %s (%d bytes)' % (out, len(data)))
        else:
            print('%3d FAILED %s' % (i, info))
    print('decoded %d of %d records, %d bytes' % (ok, len(recs), sizes))

if __name__ == '__main__':
    main()
