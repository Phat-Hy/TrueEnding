#!/usr/bin/env python3
"""Symbolize a TLS_PROFILE=1 sample dump (phase 5, 2026-11-14).

The runner's sampler (recomp/host_runner.c, `TLS_PROFILE=1`) suspends the CPU thread every
~200 us during the armed frames, reads RIP, and writes the raw samples to
logs_ap/profile_rips.bin. This script attributes each sample to the nearest preceding symbol of
the SAME exe, so the answer is "which function was on the CPU", not an impression of the
emitted C.

Usage:
    python tools/profile_map.py                      # newest exe + logs_ap/profile_rips.bin
    python tools/profile_map.py -Top 40 -Exe build\\recomp\\tls_runner.exe -Bin logs_ap\\profile_rips.bin

Notes:
  * PE VAs in `nm` are preferred-image-base + RVA. The runner records GetModuleHandle(NULL),
    which IS the loaded base. So samples are compared as (rip - loaded_base) against
    (symbol - ImageBase), both RVAs - an ASLR-relocated run still symbolizes.
  * A RIP outside the exe's text (aurora's DLL, Dawn, the OS) has no symbol and is reported as
    `<external>`: this instrument cannot see inside the DLL (see TLS_PRESENT_SPLIT for that).
"""
import argparse
import re
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
NM = ROOT / "tools" / "w64devkit" / "bin" / "nm.exe"
MAGIC = 0x544C5350524F4631  # "TLSPROF1"


def pe_image_base(path: Path) -> int:
    with open(path, "rb") as f:
        data = f.read(0x400)
    e_lfanew = struct.unpack_from("<I", data, 0x3C)[0]
    magic = struct.unpack_from("<H", data, e_lfanew + 24)[0]
    if magic == 0x20B:      # PE32+
        return struct.unpack_from("<Q", data, e_lfanew + 24 + 24)[0]
    return struct.unpack_from("<I", data, e_lfanew + 24 + 28)[0]


def load_symbols(exe: Path, image_base: int):
    """[(rva, name)] sorted. `nm` on a PE prints preferred-image-base + RVA, and the exe is
    relocated at run time (measured: loaded at 0x7FF68C4C0000, image base 0x140000000), so both
    sides are reduced to RVAs - comparing a loaded RIP to an nm address directly matches nothing
    and reports 100 % '<external>', which is what the first version of this script did."""
    out = subprocess.run([str(NM), "-n", "--defined-only", str(exe)],
                         capture_output=True, text=True)
    syms = []
    for line in out.stdout.splitlines():
        m = re.match(r"^([0-9A-Fa-f]+)\s+([TtWw])\s+(\S+)$", line.strip())
        if m:
            syms.append((int(m.group(1), 16) - image_base, m.group(3)))
    syms.sort()
    return syms


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("-Exe", default=str(ROOT / "build" / "recomp" / "tls_runner.exe"))
    ap.add_argument("-Bin", default=str(ROOT / "logs_ap" / "profile_rips.bin"))
    ap.add_argument("-Top", type=int, default=30)
    ap.add_argument("-Category", action="store_true", help="also aggregate by owner category")
    args = ap.parse_args()

    exe = Path(args.Exe)
    binp = Path(args.Bin)
    if not exe.exists():
        print(f"no exe: {exe}")
        return 2
    if not binp.exists():
        print(f"no sample dump: {binp}  (run with TLS_PROFILE=1 TLS_PROFILE_FROM=<f> TLS_PROFILE_TO=<f>)")
        return 2

    raw = binp.read_bytes()
    magic, loaded_base, count = struct.unpack_from("<QQQ", raw, 0)
    if magic != MAGIC:
        print(f"{binp} is not a TLS_PROFILE dump (magic 0x{magic:016X})")
        return 2
    samples = struct.unpack_from(f"<{count}Q", raw, 24)
    image_base = pe_image_base(exe)
    syms = load_symbols(exe, image_base)
    if not syms:
        print(f"nm produced no symbols for {exe} (stripped? rebuild without -s)")
        return 2
    starts = [s[0] for s in syms]
    text_lo, text_hi = starts[0], starts[-1]

    counts = {}
    external = 0
    below = 0
    import bisect
    for rip in samples:
        rva = rip - loaded_base
        if rva < text_lo or rva > text_hi:
            external += 1
            continue
        i = bisect.bisect_right(starts, rva) - 1
        if i < 0:
            below += 1
            continue
        name = syms[i][1]
        counts[name] = counts.get(name, 0) + 1

    total = len(samples)
    print(f"exe        : {exe.name}  image base 0x{image_base:X}  loaded 0x{loaded_base:X}")
    print(f"samples    : {total}  ({external} outside .text -> <external>, {below} below first symbol)")
    print(f"symbols    : {len(syms)}  .text RVA 0x{text_lo:X}..0x{text_hi:X}")
    print()
    print(f"  {'samples':>8} {'share':>7}  function")
    for name, n in sorted(counts.items(), key=lambda kv: -kv[1])[: args.Top]:
        print(f"  {n:8d} {100.0 * n / total:6.2f}%  {name}")
    if external:
        print(f"\n  {external} samples ({100.0 * external / total:.2f}%) are outside this exe - the aurora "
              f"DLL, Dawn or the OS. Use TLS_PRESENT_SPLIT / the DLL's own timing for those.")

    if args.Category:
        # Who owns the cost. This is the question phase 5 has to answer before any emitter work:
        # "emitter" here means the lifted guest code, and everything else is a decision about the
        # layer, the helpers, or a probe hook - none of which register caching can fix.
        def category(name: str) -> str:
            if name.startswith(("func_", "loop_", "return_dispatch")):
                return "lifted guest code"
            if name.startswith(("mem_read", "mem_write", "resolve_addr", "mmio_")):
                return "guest memory path"
            if name.startswith(("tls_store_note", "tls_read_note", "tls_record_recent_call")) or name.startswith("host_watch"):
                return "probe hooks (should be inert)"
            if name.startswith(("dolrecomp_dispatch_replacement", "dolrecomp_call", "dolrecomp_find_original",
                                "tls_run_blocks", "tls_is_system_idle")):
                return "dispatch chassis"
            if name.startswith(("xf_", "decode_", "clip_", "emit_primitive", "gx_pipeline", "tls_aurora_tap",
                                "d3d11_", "gx_", "vertex_", "batch_")):
                return "our GX CPU pipeline"
            if name.startswith(("ppc_ps", "psq_", "ppc_f", "fma", "paired_", "binary_fp", "single_fma",
                                "ppc_approx", "f32_", "f64_", "dolrecomp_f32", "classify_", "force_",
                                "round_", "quiet_nan", "ppc_fcmp", "ppc_fctiw")):
                return "guest FP / paired-single helpers"
            if name.startswith(("ppc_", "cpu_", "dol")):
                return "guest helpers"
            return "other"
        by_cat = {}
        for name, n in counts.items():
            by_cat[category(name)] = by_cat.get(category(name), 0) + n
        if external:
            by_cat["outside this exe (aurora DLL / Dawn / OS)"] = external
        print("\n  OWNER AGGREGATE")
        print(f"  {'samples':>8} {'share':>7}  category")
        for cat, n in sorted(by_cat.items(), key=lambda kv: -kv[1]):
            print(f"  {n:8d} {100.0 * n / total:6.2f}%  {cat}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
