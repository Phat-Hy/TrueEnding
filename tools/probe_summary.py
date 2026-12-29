#!/usr/bin/env python3
"""Compact summary of a tls_runner log for token-light probe readout.

Reads logs_ap/<name>.log (or any runner stdout log) and prints ONLY the lines a probe decision
needs: snapshot load/save, WATCH transitions, DumpAtPc hits (capped), the last N NAV samples,
markers, and the final frame line.  Never print the whole log; a 26 000-frame log is 3-5 MB.

Usage:
  python tools/probe_summary.py logs_ap/s61a.log [--atpc 40] [--nav 8] [--dumps logs_ap/keep/s61a]
"""
import argparse
import hashlib
import re
import sys
from pathlib import Path


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("log")
    ap.add_argument("--atpc", type=int, default=40)
    ap.add_argument("--nav", type=int, default=8)
    ap.add_argument("--dumps", default="")
    ap.add_argument("--tb", type=int, default=0, help="print first/last N [TB] lines")
    ap.add_argument("--memtrace", type=int, default=0, help="print first/last N [MemTrace] lines")
    a = ap.parse_args()
    p = Path(a.log)
    if not p.exists():
        print(f"probe_summary: missing {p}")
        return 2
    snap, watch, atpc, nav, markers, tbs, mems = [], [], [], [], [], [], []
    last_frame = ""
    n_lines = 0
    for ln in p.open(encoding="utf-8", errors="replace"):
        n_lines += 1
        if "[Snapshot]" in ln:
            snap.append(ln.rstrip())
        elif "WATCH 0x" in ln:
            watch.append(ln.rstrip())
        elif "[DumpAtPc]" in ln:
            atpc.append(ln.rstrip())
        elif "[Nav]" in ln:
            nav.append(ln.rstrip())
            if len(nav) > a.nav:
                nav.pop(0)
        elif "[TB]" in ln:
            tbs.append(ln.rstrip())
            if len(tbs) > 2 * a.tb:
                tbs.pop(0)
        elif "[MemTrace]" in ln or "[MEM] f=" in ln:
            mems.append(ln.rstrip())
            if len(mems) > 2 * a.memtrace:
                mems.pop(0)
        elif re.search(r"Seq: Game|TLS Frame 1680|\[Poke\]|ForceFieldState|Fatal|FATAL|\[Crash\]|"
                       r"^=== |Snapshot|error:|failed", ln):
            markers.append(ln.rstrip())
        if ln.startswith("[Runner] Frame "):
            last_frame = ln.rstrip()
    print(f"log: {p}  lines={n_lines}")
    print(f"--- snapshot ({len(snap)}) ---")
    for x in snap:
        print(x)
    print(f"--- watch ({len(watch)}) ---")
    for x in watch:
        print(x)
    print(f"--- DumpAtPc ({len(atpc)}) ---")
    for x in atpc[: a.atpc]:
        print(x)
    if len(atpc) > a.atpc:
        print(f"... ({len(atpc) - a.atpc} more)")
    print(f"--- nav last {len(nav)} ---")
    for x in nav:
        print(x[:300])
    if a.tb:
        print(f"--- TB ({len(tbs)} shown of many) ---")
        for x in tbs:
            print(x)
    if a.memtrace:
        print(f"--- MemTrace ({len(mems)} shown of many) ---")
        for x in mems:
            print(x)
    if markers:
        print(f"--- markers ({len(markers)}) ---")
        for x in markers[:40]:
            print(x[:300])
    print(f"--- last frame: {last_frame[:200]}")
    if a.dumps:
        d = Path(a.dumps)
        if d.is_dir():
            files = sorted(d.glob("memdump_*.bin")) + sorted(d.glob("atpc_*.bin"))
            print(f"--- dumps ({len(files)}) ---")
            for f in files:
                h = hashlib.sha256(f.read_bytes()).hexdigest()[:16]
                print(f"{h} {f.stat().st_size:>9} {f.name}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
