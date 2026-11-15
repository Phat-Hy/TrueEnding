#!/usr/bin/env python3
"""
DolRecomp PC Lifting Harness for The Last Story (USA / SLSEXJ)
Project TrueEnding

Orchestrates:
1. Exporting symbols from config/symbols.txt to DolRecomp symbol map format.
2. Invoking tools/dolrecomp.exe to statically lift orig/main.dol PowerPC code into C chunks.
3. Managing native recompilation host targets and function replacement hooks.
"""

import argparse
import os
import re
import subprocess
import sys
import time
from pathlib import Path

ROOT_DIR = Path(__file__).resolve().parent.parent
DOL_PATH = ROOT_DIR / "orig" / "main.dol"
SYMBOLS_TXT = ROOT_DIR / "config" / "symbols.txt"
BUILD_DIR = ROOT_DIR / "build"
RECOMP_DIR = BUILD_DIR / "recomp"
GENERATED_DIR = RECOMP_DIR / "generated"
SYMBOLS_MAP = BUILD_DIR / "symbols.map"
DOLRECOMP_BIN = ROOT_DIR / "tools" / "dolrecomp.exe"
GCC_BIN = ROOT_DIR / "tools" / "w64devkit" / "bin" / "gcc.exe"


def convert_symbols():
    """Convert config/symbols.txt into DolRecomp symbol map format: <addr_hex> <size_hex> <name>"""
    if not SYMBOLS_TXT.exists():
        print(f"Error: {SYMBOLS_TXT} does not exist.")
        return False

    BUILD_DIR.mkdir(parents=True, exist_ok=True)
    count = 0
    with open(SYMBOLS_TXT, "r", encoding="utf-8") as f, open(SYMBOLS_MAP, "w", encoding="utf-8") as out:
        for line in f:
            line = line.strip()
            if not line or line.startswith("//"):
                continue
            # Format: name = section:0xADDR; // type:TYPE size:0xSIZE ...
            m = re.match(r"^(\S+)\s*=\s*[^:]+:0x([0-9a-fA-F]+);\s*(?://.*size:0x([0-9a-fA-F]+))?", line)
            if m:
                name, addr_str, size_str = m.group(1), m.group(2), m.group(3)
                size = int(size_str, 16) if size_str else 0
                addr = int(addr_str, 16)
                out.write(f"{addr:08X} {size:08X} {name}\n")
                count += 1

    print(f"Exported {count} symbols to {SYMBOLS_MAP}")
    return True


def run_lift(jobs: int = 8):
    """Run DolRecomp to decompile main.dol into portable C chunks."""
    if not DOL_PATH.exists():
        print(f"Error: {DOL_PATH} does not exist. Please place original main.dol in orig/")
        return False

    if not DOLRECOMP_BIN.exists():
        print(f"Error: {DOLRECOMP_BIN} not found. Please build DolRecomp first.")
        return False

    convert_symbols()
    RECOMP_DIR.mkdir(parents=True, exist_ok=True)

    cmd = [
        str(DOLRECOMP_BIN),
        str(DOL_PATH),
        "SLSEXJ",
        str(RECOMP_DIR),
        f"-j{jobs}",
        "--map",
        str(SYMBOLS_MAP),
    ]

    print(f"Executing: {' '.join(cmd)}")
    t0 = time.time()
    res = subprocess.run(cmd)
    t1 = time.time()

    if res.returncode != 0:
        print(f"Error: DolRecomp failed with exit code {res.returncode}")
        return False

    print(f"Lifting completed successfully in {t1 - t0:.2f} seconds.")
    print(f"Generated C chunks: {GENERATED_DIR / 'chunks'}")
    return True


def check_status():
    """Report status of the lifted C chunks and toolchain."""
    print("=== DolRecomp PC Lifting Status ===")
    print(f"DOL Binary:          {DOL_PATH} ({'Exists' if DOL_PATH.exists() else 'Missing'})")
    print(f"DolRecomp Tool:      {DOLRECOMP_BIN} ({'Ready' if DOLRECOMP_BIN.exists() else 'Missing'})")
    print(f"Host GCC Compiler:   {GCC_BIN} ({'Ready' if GCC_BIN.exists() else 'Missing'})")

    if (GENERATED_DIR / "chunks").exists():
        chunks = list((GENERATED_DIR / "chunks").glob("*.c"))
        print(f"Lifted C Chunks:     {len(chunks)} chunk files in {GENERATED_DIR / 'chunks'}")
        if (GENERATED_DIR / "generated_symbols.h").exists():
            with open(GENERATED_DIR / "generated_symbols.h", "r", encoding="utf-8") as f:
                first_lines = [next(f) for _ in range(10)]
            for l in first_lines:
                if "DOLRECOMP_SYMBOL_COUNT" in l:
                    print(f"Executable Symbols:  {l.strip().split()[-1]}")
    else:
        print("Lifted C Chunks:     None (run 'python tools/recomp_harness.py lift' to generate)")


def compile_test():
    """Verify host compilation of a lifted chunk with host GCC."""
    if not GCC_BIN.exists():
        print(f"Error: Host GCC not found at {GCC_BIN}")
        return False

    chunk_sample = GENERATED_DIR / "chunks" / "chunk_0000_text0_80004000.c"
    if not chunk_sample.exists():
        print(f"Error: {chunk_sample} not found. Run lift first.")
        return False

    test_obj = RECOMP_DIR / "test_chunk_0000.o"
    cmd = [
        str(GCC_BIN),
        "-c",
        str(chunk_sample),
        "-o",
        str(test_obj),
        "-I",
        str(ROOT_DIR / "tools" / "DolRecomp" / "src"),
        "-O2",
    ]
    print(f"Compiling test chunk: {' '.join(cmd)}")
    t0 = time.time()
    res = subprocess.run(cmd)
    t1 = time.time()

    if res.returncode == 0 and test_obj.exists():
        print(f"Success! Native x64 object generated ({test_obj.stat().st_size} bytes) in {t1 - t0:.2f}s")
        return True
    else:
        print(f"Compilation failed with exit code {res.returncode}")
        return False


def build_runner(jobs: int = 12):
    """Compile all lifted chunks and link the native PC host runner."""
    from concurrent.futures import ThreadPoolExecutor

    chunks_dir = GENERATED_DIR / "chunks"
    obj_dir = RECOMP_DIR / "chunks"
    obj_dir.mkdir(parents=True, exist_ok=True)

    if not chunks_dir.exists():
        print(f"Error: {chunks_dir} not found. Run 'python tools/recomp_harness.py lift' first.")
        return False

    chunk_files = sorted(list(chunks_dir.glob("*.c")))
    if not chunk_files:
        print(f"Error: no chunks found in {chunks_dir}")
        return False

    # CODEGEN-FLAG A/B (phase 5 pre-work). The chunk flags are not a guess to be tried once and
    # forgotten: `-O2` on the chunks was measured to *lose* 9 %, so instruction selection stayed at
    # `-O1` — and the ARCHITECTURE was left at the generic x86-64 baseline for far longer than it
    # should have been. Measured 2026-11-14, interleaved pairs on one scene: `-march=x86-64-v3` cuts
    # the field's guest CPU from **46.9 to 30.4 ms (-35 %)** and the field frame from **78.5 to
    # 60.9 ms** (12.7 -> 16.6 fps) with the drawing bit-identical (261 681 vtx on both arms).
    # `-march=native` on this i7-13620H (alderlake) produced a **byte-identical binary** to
    # x86-64-v3, so the ISA level IS the whole win and v3 is portable to any Haswell-or-later
    # x86-64. Hence the default below. `TLS_CFLAGS_CHUNKS=` (empty) builds the old generic binary
    # for an A/B.
    #
    # These variables let a session build a candidate without editing this file, and — the part that
    # matters — the flag string is STAMPED into build/, so a changed flag set FORCES a full recompile
    # (459 chunks, ~6 min). Without the stamp an incremental build would silently relink objects
    # compiled under the old flags and report a hash that means nothing.
    _chunk_env = os.environ.get("TLS_CFLAGS_CHUNKS")
    chunk_flags = ("-march=x86-64-v3" if _chunk_env is None else _chunk_env).strip()
    support_flags = os.environ.get("TLS_CFLAGS_SUPPORT", "").strip()
    # A flag STRING becomes argv words: `-march=x86-64-v3 -O2` passed as one argv element is
    # rejected by cc1 ("bad value ... for '-march='"), which is exactly what happened the first
    # time this was tried.
    chunk_flag_args = chunk_flags.split()
    support_flag_args = support_flags.split()
    if chunk_flags or support_flags:
        print(f"codegen flags: chunks '{chunk_flags or '-'}' support '{support_flags or '-'}'")
    stamp = RECOMP_DIR / "cflags.stamp"
    flags_now = f"chunks={chunk_flags}|support={support_flags}"
    flags_prev = ""
    if stamp.exists():
        try:
            flags_prev = stamp.read_text(encoding="utf-8").strip()
        except OSError:
            flags_prev = ""
    # A scope whose flag string differs from the one stamped forces a recompile EVEN WHEN THE
    # STRING IS EMPTY. The first version of this check also required `and chunk_flags` /
    # `and support_flags`, which made the two most important A/B arms impossible: setting
    # `TLS_CFLAGS_CHUNKS=` (the generic-ISA control §5o's reproduce block documents) or
    # `TLS_CFLAGS_SUPPORT=` re-stamped the file but left every object built under the OTHER
    # flags, and the build then reported a hash that belonged to the wrong code. Found
    # 2026-11-14 while setting up the support-object `-march` experiment: the "restore the
    # shipped binary" step produced `6D10460D…` instead of `2B07723D…` and the only tell was
    # the missing `Compiling …` lines.
    force_chunks = ("chunks=" + chunk_flags) not in flags_prev.split("|")
    force_support = ("support=" + support_flags) not in flags_prev.split("|")
    flags_changed = flags_prev != flags_now
    if flags_changed and (chunk_flags or support_flags or flags_prev):
        print("flag set changed: the objects it governs are being recompiled")
        if force_chunks:
            print(f"  chunks  : rebuilding 459 objects with '{chunk_flags or '(generic x86-64, no -march)'}'")
        if force_support:
            print(f"  support : rebuilding the 13 support objects with '{support_flags or '(generic x86-64, no -march)'}'")
    # The stamp is written AFTER a successful build, never before it. Writing it up front made it
    # describe the REQUESTED flags rather than the flags the objects on disk were actually built
    # with, so once any rebuild was skipped the stamp could never detect the mismatch again: that
    # is how the tree ended up claiming `support=` while every support object was `-march=x86-64-v3`.
    # A stamp that lies is worse than no stamp, because the flag-stamp rule above relies on it.

    # 0. Regenerate the replacement-dispatch gate table (merge of track-b b453ce56, phase 2).
    # replacements.c gates its 355-case switch on an exact address set generated from that
    # switch's own labels; adding a case without regenerating the table would silently skip the
    # new handler, so the build regenerates it every time rather than trusting a hand-edited file.
    gate_gen = ROOT_DIR / "tools" / "gen_repl_gate.py"
    if gate_gen.exists():
        res = subprocess.run([sys.executable, str(gate_gen)])
        if res.returncode != 0:
            print("Failed to regenerate recomp/tls_repl_gate_table.inc")
            return False

    # 1. Compile core support objects
    support_files = [
        (ROOT_DIR / "tools" / "DolRecomp" / "src" / "cpu" / "cpu.c", RECOMP_DIR / "cpu.o"),
        (ROOT_DIR / "tools" / "DolRecomp" / "src" / "frontend" / "container" / "dol.c", RECOMP_DIR / "dol.o"),
        (ROOT_DIR / "recomp" / "replacements.c", RECOMP_DIR / "replacements.o"),
        (ROOT_DIR / "recomp" / "gfx_d3d11.c", RECOMP_DIR / "gfx_d3d11.o"),
        (ROOT_DIR / "recomp" / "gfx_d3d12.c", RECOMP_DIR / "gfx_d3d12.o"),
        (ROOT_DIR / "recomp" / "gfx_backend.c", RECOMP_DIR / "gfx_backend.o"),
        (ROOT_DIR / "recomp" / "audio_player.c", RECOMP_DIR / "audio_player.o"),
        (ROOT_DIR / "recomp" / "gx_pipeline.c", RECOMP_DIR / "gx_pipeline.o"),
        (ROOT_DIR / "recomp" / "gx_fifo_capture.c", RECOMP_DIR / "gx_fifo_capture.o"),
        (ROOT_DIR / "recomp" / "aurora_live_host.c", RECOMP_DIR / "aurora_live_host.o"),
        (ROOT_DIR / "recomp" / "tls_debug.c", RECOMP_DIR / "tls_debug.o"),
        # Guest address -> "name+0xNN" for every probe that prints a PC (config/symbols.txt,
        # which Track A maintains). Inert when the file is absent.
        (ROOT_DIR / "recomp" / "tls_sym.c", RECOMP_DIR / "tls_sym.o"),
        (ROOT_DIR / "recomp" / "host_runner.c", RECOMP_DIR / "host_runner.o"),
    ]

    includes = [
        "-I", str(ROOT_DIR / "recomp"),
        "-I", str(ROOT_DIR / "tools" / "DolRecomp" / "src"),
        "-I", str(GENERATED_DIR),
    ]

    # Header dependencies. The incremental check below used to compare only against
    # the .c file's mtime, so editing a header silently left stale objects behind.
    # That is not a cosmetic problem: raising GX_MAX_BATCH_VERTICES in gx_pipeline.h
    # rebuilt gx_pipeline.o (which emits the vertices) but not gfx_d3d11.o (which
    # sizes the D3D11 vertex buffer from the same macro), and the next frame
    # memcpy'd 40 MB into a 10 MB buffer - SIGSEGV inside d3d11_present().
    # Source files under recomp/ only see recomp/ headers; the generated chunks also
    # include tools/DolRecomp/src headers, so those two scopes are tracked separately.
    def newest_mtime(roots):
        newest = 0.0
        newest_path = None
        for root in roots:
            if not root.exists():
                continue
            for pattern in ("*.h", "*.hpp"):
                for header in root.rglob(pattern):
                    mtime = header.stat().st_mtime
                    if mtime > newest:
                        newest = mtime
                        newest_path = header
        return newest, newest_path

    recomp_header_mtime, recomp_header = newest_mtime([ROOT_DIR / "recomp"])
    framework_header_mtime, framework_header = newest_mtime(
        [ROOT_DIR / "include", ROOT_DIR / "tools" / "DolRecomp" / "src"]
    )

    for src, obj in support_files:
        needs = not obj.exists() or obj.stat().st_mtime < src.stat().st_mtime
        if force_support:
            needs = True   # see the flag stamp above: applies even when the string is empty
        if not needs and recomp_header_mtime > obj.stat().st_mtime:
            needs = True
        # The support objects include cpu/cpu.h and the rest of tools/DolRecomp/src through
        # generated.h, so a framework header change invalidates them too (track-b b453ce56).
        # Until this check existed, changing cpu.h rebuilt all 459 chunks and left
        # replacements.o (and the other support objects) compiled against the OLD header: the
        # link then failed with undefined references the inline header had removed, or - worse -
        # succeeded with two different struct layouts. This matters the moment a DolRecomp patch
        # (0002's dirty bitmap) touches cpu.h.
        if not needs and framework_header_mtime > obj.stat().st_mtime:
            needs = True
        # gfx_d3d11.c #includes build/recomp/gx_shaders_d3d11.inl, which
        # tools/compile_shaders.py regenerates. That file lives under build/, so
        # newest_mtime() never sees it and editing a shader used to leave the OLD
        # bytecode linked in - measured in 5c.43 E: a corrected TEV alpha stage rebuilt
        # "successfully" and changed not one pixel because gfx_d3d11.o was stale.
        if not needs and obj.name == "gfx_d3d11.o":
            shader_inl = RECOMP_DIR / "gx_shaders_d3d11.inl"
            if shader_inl.exists() and shader_inl.stat().st_mtime > obj.stat().st_mtime:
                needs = True
        if needs:
            # obj may not exist yet (first build, or an object deleted by hand) - stat()ing it
            # unguarded raised FileNotFoundError instead of compiling it.
            if recomp_header is not None and obj.exists() and recomp_header_mtime > obj.stat().st_mtime:
                print(f"Compiling {src.name} -> {obj.name}... (header {recomp_header.relative_to(ROOT_DIR)})")
            else:
                print(f"Compiling {src.name} -> {obj.name}...")
            cmd = [str(GCC_BIN), "-c", str(src), "-o", str(obj)] + includes + ["-O2"] + support_flag_args
            res = subprocess.run(cmd)
            if res.returncode != 0:
                print(f"Failed to compile {src}")
                return False

    # 2. Compile chunks in parallel (with incremental check)
    to_compile = []
    all_objs = [str(obj.resolve()) for _, obj in support_files]
    for c_file in chunk_files:
        o_file = obj_dir / (c_file.stem + ".o")
        all_objs.append(str(o_file.resolve()))
        needs = not o_file.exists() or o_file.stat().st_mtime < c_file.stat().st_mtime
        if not needs and framework_header_mtime > o_file.stat().st_mtime:
            needs = True
        if force_chunks:
            needs = True   # the codegen flag set changed: no object may survive it (empty included)
        if needs:
            to_compile.append((c_file, o_file))

    print(f"Total chunks: {len(chunk_files)} ({len(to_compile)} to compile, {len(chunk_files) - len(to_compile)} cached)")

    if to_compile:
        def compile_chunk(item):
            src, obj = item
            cmd = [str(GCC_BIN), "-c", str(src), "-o", str(obj)] + includes + ["-O1", "-pipe"] + chunk_flag_args
            res = subprocess.run(cmd)
            return res.returncode == 0

        t0 = time.time()
        print(f"Compiling {len(to_compile)} chunks with {jobs} worker threads...")
        with ThreadPoolExecutor(max_workers=jobs) as ex:
            results = list(ex.map(compile_chunk, to_compile))
        t1 = time.time()

        if not all(results):
            print("Error: one or more chunks failed to compile.")
            return False
        print(f"Chunk compilation completed in {t1 - t0:.2f} seconds.")

    # 3. Link executable using response file
    runner_exe = RECOMP_DIR / "tls_runner.exe"
    rsp_path = RECOMP_DIR / "objects.rsp"
    with open(rsp_path, "w", encoding="utf-8") as f:
        for obj in all_objs:
            f.write(f'"{obj.replace(os.sep, "/")}"\n')

    print(f"Linking {runner_exe.name} with {len(all_objs)} object files...")
    # TLS_LDFLAGS exists for `-flto`: an LTO build is only half done at compile time — the link
    # step is where the whole-program optimization actually happens, so a chunk compiled with
    # -flto and linked without it produces either a link error or non-optimized code, and the
    # binary hash would look plausible either way. Empty by default.
    ld_flags = os.environ.get("TLS_LDFLAGS", "").strip()
    if ld_flags:
        print(f"codegen flags: link '{ld_flags}'")
    link_cmd = [
        str(GCC_BIN),
        f"@{rsp_path}",
        "-o", str(runner_exe),
    ] + ld_flags.split() + [
        "-lm",
        "-lgdi32",
        "-luser32",
        "-ld3d12",
        "-ld3d11",
        "-ldxgi",
        "-ldxguid",
        "-lwinmm",
    ]
    t0 = time.time()
    res = subprocess.run(link_cmd)
    t1 = time.time()

    if res.returncode != 0 or not runner_exe.exists():
        print(f"Error: linking failed with exit code {res.returncode}")
        return False

    print(f"SUCCESS! Built native PC runner: {runner_exe} ({runner_exe.stat().st_size / (1024*1024):.2f} MB) in {t1 - t0:.2f}s")
    # Only now is the flag set the truth about build/recomp/*.o (see the note where the previous
    # stamp was read above).
    try:
        stamp.write_text(flags_now, encoding="utf-8")
    except OSError as exc:
        print(f"warning: could not write {stamp}: {exc} (the next build will recompile everything)")
    return True


def run_runner(blocks: int = 10000):
    """Run the native PC runner against the original main.dol."""
    runner_exe = RECOMP_DIR / "tls_runner.exe"
    if not runner_exe.exists():
        print(f"Runner executable {runner_exe} not found. Building first...")
        if not build_runner():
            return False

    cmd = [str(runner_exe), "--dol", str(DOL_PATH), "--blocks", str(blocks)]
    print(f"Executing: {' '.join(cmd)}\n")
    res = subprocess.run(cmd)
    return res.returncode == 0


def main():
    parser = argparse.ArgumentParser(description="DolRecomp PC Lifting Harness for The Last Story")
    parser.add_argument(
        "action",
        choices=["lift", "status", "convert-symbols", "compile-test", "build-runner", "run"],
        default="status",
        nargs="?",
        help="Action to perform",
    )
    parser.add_argument("-j", "--jobs", type=int, default=12, help="Number of worker jobs for parallel work")
    parser.add_argument("--blocks", type=int, default=10000, help="Max blocks to execute in runner")
    args = parser.parse_args()

    if args.action == "convert-symbols":
        convert_symbols()
    elif args.action == "lift":
        run_lift(jobs=args.jobs)
    elif args.action == "status":
        check_status()
    elif args.action == "compile-test":
        compile_test()
    elif args.action == "build-runner":
        build_runner(jobs=args.jobs)
    elif args.action == "run":
        run_runner(blocks=args.blocks)


if __name__ == "__main__":
    main()

