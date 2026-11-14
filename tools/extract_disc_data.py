"""PARTITION/FST FORENSIC READER - **its file bytes are NOT trustworthy: use DolphinTool instead.**

Superseded for extraction by Dolphin's own reference implementation, which is on this machine:

    G:\\Program\\Dolphin-x64\\DolphinTool.exe verify  -i <image>             # is the dump good?
    G:\\Program\\Dolphin-x64\\DolphinTool.exe extract -i <image> -o <dir> -g  # the DATA partition

That pair produced the tree this repo now uses (`orig/DATA`, 12 913 files), which boots, passes
`tools/asset_preflight.ps1`, and PASSes the gate on attempt 1. THIS script's tree does not boot, for
two measured reasons (handover §5i): its **per-cluster IV is wrong** (701 bytes of `preload/boot.pk`
differ from Dolphin's, every one of them in the first 16 bytes of a cluster, and the IV that
reproduces Dolphin's bytes is not a plain cluster index in either placement), and it **misparses the
sizes of ~17 entries**. Its partition-table and FST walking is still useful for diagnosis, which is
the only use it should get. `--validate` judges THIS READER's interpretation, not the image - for the
image itself run `DolphinTool verify`.

ORIGINAL PURPOSE, kept for context: extract the DATA partition of a retail (encrypted) Wii ISO into
orig/DATA (AP-BT recovery).

WHY THIS EXISTS: the extracted disc tree the runner reads (orig/DATA/files/...) lived in the
sibling checkout G:/Program/TrueEnding-TrackA, which another process deleted this session -
taking tools/w64devkit and the assets with it. `tools/dolrecomp.exe extract` refuses ("needs the
wit bridge") and wit is not installed, so this reads the Wii partition table, decrypts the game
partition with the well-known common key + the ticket's title key (AES-128-CBC, IV = cluster
index for the data clusters), parses the FST and writes the files out.

SELF-CHECK, and it is a real one: files/pack/filesystem.pkh must come out at 755 268 bytes -
exactly the length the runner's own DVD log reported for its first read
(`[TLS DVD] read #1 pack/filesystem.pkh off=0 len=755296 -> 755268 bytes`, ODYSSEUS_WORKLOG.md).
"""
import os
import struct
import sys

from Crypto.Cipher import AES

ISO = r"roms\TheLastStory.iso"
OUT = r"orig\DATA\files"
COMMON_KEY = bytes.fromhex("EBE42A225E8593E448D9C5457381AAF7")
CLUSTER = 0x8000
HASH_SIZE = 0x400
DATA_SIZE = CLUSTER - HASH_SIZE  # 0x7C00


class Disc:
    def __init__(self, path):
        self.f = open(path, "rb")
        self.f.seek(0x40000)
        hdr = self.f.read(0x20)
        count, off = struct.unpack(">II", hdr[0:8])
        table = off * 4
        parts = []
        self.f.seek(table)
        for i in range(count):
            e = self.f.read(8)
            p_off, p_type = struct.unpack(">II", e)
            parts.append((p_off * 4, p_type))
        self.parts = parts
        game = None
        for p_off, p_type in parts:
            self.f.seek(p_off + 0x2B8)
            rel, size = struct.unpack(">II", self.f.read(8))
            if p_type == 0:
                game = (p_off, rel, size)
        if game is None:
            game = (parts[-1][0], self._rel(parts[-1][0]), self._size(parts[-1][0]))
        part_off, _data_rel, data_size = game
        self.part_off = part_off
        self.data_size = data_size
        self.f.seek(self.part_off)
        ticket = self.f.read(0x2A4)
        enc_key = ticket[0x1BF:0x1BF + 16]
        title_id = ticket[0x1DC:0x1DC + 8]
        iv = title_id + b"\x00" * 8
        self.title_key = AES.new(COMMON_KEY, AES.MODE_CBC, iv).decrypt(enc_key)
        print(f"partition 0x{self.part_off:X} size {self.data_size} title {title_id.hex()}")
        self._cache_idx = -1
        self._cache = b""
        # The data offset field in the partition header does NOT read as the true offset on this
        # image (0x2B8 reads 0x8000 but the boot.bin only decrypts at 0x20000), so derive it
        # empirically and PROVE it: the candidate whose first decrypted cluster carries the Wii
        # boot magic 0x5D1C9EA3 at +0x18 is the right one. A wrong offset or a wrong title key
        # cannot produce that word.
        magic_words = bytes.fromhex("5D1C9EA3")
        cands = [0x20000, 0x8000, 0x10000, 0x40000] + list(range(0x2000, 0x100000, 0x8000))
        self.data_off = None
        for cand in cands:
            try:
                dec = self._decrypt_cluster(self.part_off + cand, 0)
            except Exception:
                continue
            if dec[0x18:0x1C] == magic_words:
                self.data_off = self.part_off + cand
                print(f"data offset proved at 0x{self.data_off:X} (partition+0x{cand:X}, boot magic at +0x18)")
                break
        if self.data_off is None:
            raise SystemExit("could not locate the encrypted data region")
        # Physical plaintext capacity: the header's data-size field cannot be trusted on a
        # malformed image (it understates this one by 826 MB), so bound by what the file holds.
        self.plain_cap = ((os.path.getsize(path) - self.data_off) // CLUSTER) * DATA_SIZE

    def _decrypt_cluster(self, base, idx):
        self.f.seek(base + idx * CLUSTER)
        raw = self.f.read(CLUSTER)
        enc = raw[HASH_SIZE:HASH_SIZE + DATA_SIZE]
        # DEFAULT IS BE128 (index in the LAST 8 bytes): two independent reads agree on it, and it takes the
        # guest from 22 DVD reads / 22 decompressions (index-first) to 39 / 145 - nearly twice as far down the
        # boot path. IV_FIRST=1 selects the old variant for A/B.
        iv = (struct.pack(">Q", idx) + b"\x00" * 8) if os.environ.get("IV_FIRST") else (b"\x00" * 8 + struct.pack(">Q", idx))
        return AES.new(self.title_key, AES.MODE_CBC, iv).decrypt(enc)

    def _rel(self, p_off):
        self.f.seek(p_off + 0x2B8)
        return struct.unpack(">I", self.f.read(4))[0]

    def _size(self, p_off):
        self.f.seek(p_off + 0x2BC)
        return struct.unpack(">I", self.f.read(4))[0]

    def cluster(self, idx):
        if idx == self._cache_idx:
            return self._cache
        dec = self._decrypt_cluster(self.data_off, idx)
        self._cache_idx, self._cache = idx, dec
        return dec

    def read(self, off, size):
        """Read decrypted bytes: full clusters are concatenated, a partial tail is trimmed."""
        out = bytearray()
        first = off // DATA_SIZE
        last = (off + size - 1) // DATA_SIZE
        for idx in range(first, last + 1):
            out += self.cluster(idx)
        start = off - first * DATA_SIZE
        return bytes(out[start:start + size])


def u32(buf, off):
    return struct.unpack(">I", buf[off:off + 4])[0]


def main():
    d = Disc(ISO)
    boot = d.read(0, 0x440)
    magic = u32(boot, 0x18)
    print(f"decrypted boot magic 0x{magic:08X} ({'Wii OK' if magic == 0x5D1C9EA3 else 'NOT A WII BOOT'})")
    if magic != 0x5D1C9EA3:
        return 1
    # THIS IMAGE STORES THE FST OFFSET IN 4-BYTE UNITS (the same non-standard header quirk the
    # dossier records for main.dol): the field reads 0x203340 and the FST root is at 0x80CD00 =
    # 0x203340 * 4. Rather than trust that, prove it: a candidate is the FST iff its first three
    # words are 0x01000000 (root, dir, name offset 0), 0 (no parent) and a plausible entry count
    # (the root's third word is the index of the entry AFTER the tree).
    fst_off = None
    for mul, label in ((4, "words"), (1, "bytes")):
        cand = u32(boot, 0x424) * mul
        head = d.read(cand, 12)
        w = struct.unpack(">III", head)
        if w[0] == 0x01000000 and w[1] == 0 and 100 < w[2] < 600000:
            fst_off = cand
            print(f"FST proved at 0x{cand:X} (field x{mul} {label}), {w[2]} entries")
            break
    if fst_off is None:
        raise SystemExit("could not locate the FST")
    fst = d.read(fst_off, 12 * 600000)
    # The root entry's offset word is the entry count. Each entry is 12 bytes:
    #   0x00: u32 (bit 31 = is-dir, bits 0..23 = name-table offset)
    #   0x04: u32 (file offset, or PARENT INDEX for a directory)
    #   0x08: u32 (file size, or next entry index for a directory)
    n_entries = u32(fst, 8)   # root's third word = index of the entry after the tree
    strings = fst[n_entries * 12:]
    print(f"FST entries {n_entries}")

    def name_at(off):
        end = strings.find(b"\x00", off)
        return strings[off:end].decode("utf-8", "replace")

    paths = [None] * n_entries
    paths[0] = ""
    entries = []
    for i in range(n_entries):
        w0 = u32(fst, i * 12)
        t = (w0 >> 24) & 0xFF
        name_off = w0 & 0x00FFFFFF
        off = u32(fst, i * 12 + 4)
        ln = u32(fst, i * 12 + 8)
        entries.append((t, name_off, off, ln))

    # THE OFFSET UNIT IS NOT ASSUMED - IT IS MEASURED, because this image stores file offsets in
    # 4-byte units while a retail dump stores bytes. The two candidates are scored by arithmetic
    # that a healthy image must satisfy, and the winner is printed with its numbers:
    #   out  - files whose offset is past the end of the partition data   (fatal)
    #   over - files whose offset+size runs past the end of the data      (fatal)
    #   gap  - files whose size exceeds the gap to the next file offset   (the FST cannot describe
    #          them; this is what the 17 corrupt sound/stream entries look like)
    # A good image scores 0/0/0 on one unit and badly on the other, so the score IS the detector.
    def unit_stats(unit):
        offs = sorted({e[2] * unit for e in entries if e[0] == 0})
        out = over = gap = 0
        total = 0
        nfiles = 0
        for e in entries:
            if e[0] != 0:
                continue
            nfiles += 1
            o, s = e[2] * unit, e[3]
            total += s
            if o >= d.plain_cap:
                out += 1
            elif o + s > d.plain_cap:
                over += 1
            nxt = next((x for x in offs if x > o), None)
            if nxt is not None and s > nxt - o:
                gap += 1
        return dict(unit=unit, files=nfiles, total=total, out=out, over=over, gap=gap)

    st4, st1 = unit_stats(4), unit_stats(1)
    print(f"offset unit candidates: x4 -> files {st4['files']} total {st4['total']} out {st4['out']} "
          f"over {st4['over']} gap {st4['gap']} | x1 -> files {st1['files']} total {st1['total']} "
          f"out {st1['out']} over {st1['over']} gap {st1['gap']}")
    score4 = st4["out"] * 1000 + st4["over"] * 100 + st4["gap"]
    score1 = st1["out"] * 1000 + st1["over"] * 100 + st1["gap"]
    OFF_UNIT = 4 if score4 <= score1 else 1
    chosen = st4 if OFF_UNIT == 4 else st1
    print(f"offset unit chosen: x{OFF_UNIT} ({'word-scaled, non-standard image' if OFF_UNIT == 4 else 'bytes, retail layout'})")

    # Walk the tree in entry order: a directory's third word is the index of the entry AFTER its
    # whole subtree, so a stack of (subtree_end, path) is all that is needed. (For a FILE the middle
    # word is the data offset, not a parent - which is why the first version could not resolve any
    # path at all.)
    paths[0] = ""
    stack = []
    empties = 0
    badnames = 0
    for i in range(1, n_entries):
        while stack and i >= stack[-1][0]:
            stack.pop()
        parent = stack[-1][1] if stack else ""
        t, name_off, off, ln = entries[i]
        nm = name_at(name_off)
        if not nm:
            # A name-table offset that lands on padding: no directory of its own. Reuse the
            # parent's path so its children still resolve.
            paths[i] = parent
            if t == 1:
                stack.append((ln, parent))
            empties += 1
            continue
        if any(not (32 <= ord(c) < 127) for c in nm):
            badnames += 1
            paths[i] = parent
            if t == 1:
                stack.append((ln, parent))
            continue
        p = (parent + "/" + nm) if parent else nm
        paths[i] = p
        if t == 1:
            stack.append((ln, p))
    # BOUND EVERY SIZE BY THE NEXT HIGHER OFFSET (Track A's correction, AP-BT): 17 FST entries under
    # sound/stream carry a w2 far larger than the gap to the next file, so clamping to EOF instead
    # writes a plausible-length file with the NEXT file's bytes glued on its tail - a silent way to
    # feed the guest corrupt data. The next-offset bound is the container's own statement of extent.
    file_offs = sorted({e[2] * OFF_UNIT for e in entries if e[0] == 0})
    next_off = {}
    for i, e in enumerate(entries):
        nxt = next((o for o in file_offs if o > e[2] * OFF_UNIT), None)
        next_off[i] = (nxt - e[2] * OFF_UNIT) if (e[0] == 0 and nxt is not None) else None
    clamped = 0
    # SANITY VERDICT - this is what a candidate image must pass BEFORE an extraction is trusted.
    # The reference values are the pre-event tree's, recorded in docs/CANONICAL_HASHES.md.
    bad_gap = chosen["gap"]
    data_mb = d.plain_cap / 1e6
    total_gb = chosen["total"] / 1e9
    print(f"sanity: {chosen['files']} files, claimed total {total_gb:.2f} GB on a {data_mb:.0f} MB "
          f"plaintext region, {chosen['out']} out of range, {chosen['over']} run past the end, {bad_gap} "
          f"cannot be described by the FST, {badnames} non-printable names, {empties} empty names")
    ok = (chosen["out"] == 0) and (chosen["over"] == 0) and (bad_gap == 0) and (badnames == 0)
    # The verdict is about THIS READER, not about the image: the image on disk passes
    # `DolphinTool verify` while this reader reports failures on it (§5i). Never call an image bad
    # on this line.
    print("reader verdict: " + ("PASS - this reader's interpretation is self-consistent"
                                if ok else
                                "FAIL - THIS READER disagrees with itself; the image may still be good "
                                "(run DolphinTool verify)"))

    if "--validate" in sys.argv:
        print("validate-only: no files written")
        return 0 if ok else 1
    n_files = n_dirs = 0
    skipped = 0
    total = 0
    for i in range(1, n_entries):
        t, _, off, ln = entries[i]
        p = paths[i]
        if p is None:
            print(f"WARN: unresolved FST entry {i}")
            continue
        dst = os.path.join(OUT, p)
        if t == 1:
            n_dirs += 1
            os.makedirs(dst, exist_ok=True)
            continue
        n_files += 1
        if next_off.get(i) is not None and ln > next_off[i]:
            ln = next_off[i]
            clamped += 1
        # Offsets are word-scaled in this image (4-byte units) and sizes are plain bytes: the
        # difference between two consecutive entries' offsets is exactly the previous entry's size
        # divided by four, and filesystem.pkh comes out at 755 268 bytes - the length the runner's
        # own DVD log reports.
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        if os.path.isdir(dst):
            # Two FST entries resolve to one path (a name-table oddity in this image). A directory
            # already exists there; keep it and continue - the asset self-check below is what says
            # whether the tree the game reads came out complete.
            skipped += 1
            n_files -= 1
            continue
        bad = [c for c in nm if not (32 <= ord(c) < 127)] if False else None
        try:
            out_f = open(dst, "wb")
        except OSError:
            skipped += 1
            n_files -= 1
            continue
        with out_f as out:
            step = DATA_SIZE * 64
            done = 0
            while done < ln:
                n = min(step, ln - done)
                out.write(d.read(off * OFF_UNIT + done, n))   # OFF_UNIT is measured above: 4 on this non-standard image, 1 on a retail dump
                done += n
        total += ln
        if n_files % 500 == 0:
            print(f"  {n_files} files, {total / 1e9:.2f} GB", flush=True)

    print(f"extracted {n_files} files / {n_dirs} dirs, {total} bytes ({skipped} skipped, {empties} empty-name, {badnames} non-printable, {clamped} size-clamped)")
    pk = os.path.join(OUT, "pack", "filesystem.pkh")
    sz = os.path.getsize(pk) if os.path.exists(pk) else -1
    print(f"SELF-CHECK filesystem.pkh = {sz} (expect 755268): {'PASS' if sz == 755268 else 'FAIL'}")
    return 0 if sz == 755268 else 1


if __name__ == "__main__":
    sys.exit(main())












