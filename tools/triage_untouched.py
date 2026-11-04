"""Triage the expressible queue for functions with NO row anywhere inside - the triage that knows
about PARTIAL migrations. `build/triage_hazards.py` (AP-CU 7) and --classify both skip a function only
when its ENTRY pc has a row, so a function that is 96 of 119 pieces migrated still reads as unmigrated
there and sits at the top of the queue forever. This one skips a function when ANY manifest pc lies in
[entry, end). Written 2026-11-04 (AP-DA) for the next session; run from the workspace root:
    python tools/triage_untouched.py [N]
"""
import sys, pathlib
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent.parent / "tools"))
import port_split_bl as P
chunks, funcs = P.Chunks(), P.parse_symbols()
rows_done = P.manifest_pcs() | P.replacements()
rows = []
skipped_partial = 0
for r, f, ch, d in P._queue_rows():
    inside = any(f["addr"] <= pc < f["end"] for pc in rows_done)
    if inside:
        if f["addr"] not in rows_done:
            skipped_partial += 1
        continue
    cls, calls = P.classify(funcs, chunks, f)
    if cls not in ("split", "inline", "mixed"):
        continue
    pieces, _ = P.plan(funcs, chunks, f)
    cuts = [p["pc"] for p in pieces]
    clean = [p for p in pieces if not P.piece_hazards(funcs, chunks, f, p, cuts)]
    def ninstr(q):
        # 5c.46 AP-DG: a piece's instructions live in the chunk of the PIECE's pc, which is not the
        # entry's chunk for a function that crosses a 16 KiB boundary.
        return sum(1 for a, m, o in chunks.instrs(P.chunk_base(q["pc"])) if q["pc"] <= a < q["end"])
    ci = sum(ninstr(p) for p in clean)
    rows.append((len(clean), ci / max(1, len(clean)), r["rank"], f["addr"], r["name"], r["file"], cls, len(pieces), ci))
rows.sort(key=lambda x: (-x[0], x[1]))
print("functions with NO row anywhere inside: %d (skipped %d with rows inside only)" % (len(rows), skipped_partial))
print("rank  pc        name                          cls    pieces clean cleanI per-row file")
limit = int(sys.argv[1]) if len(sys.argv) > 1 else 16
for clean, per, rank, addr, name, f, cls, pieces, ci in rows[:limit]:
    print("%-4d  %08X  %-28.28s %-6s %-5d %-5d %-6d %-6.1f %s" % (rank, addr, name, cls, pieces, clean, ci, per, f))
print("\nTOTAL clean pieces available in untouched functions:",
      sum(r[0] for r in rows))
