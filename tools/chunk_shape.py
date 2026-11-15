#!/usr/bin/env python3
"""Static shape report for the lifted chunks (phase 5 pre-work, 2026-11-14).

Counts the things the emitter decides, per generated chunk, so a claim about "the code
shape" is a number instead of an impression:

  instructions   one `label_` per guest instruction
  blocks         a block ends at `return;` (chassis exit) or `goto label_` (local exit)
  pc stores      `ctx->pc = 0x...;` materialised before an instruction
  store notes    `tls_store_note(...)` beside every lifted store
  mem ops        mem_read*/mem_write* call sites

Usage: python tools/chunk_shape.py [chunk_dir]
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CHUNK_DIR = Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "build" / "recomp" / "generated" / "chunks"

RE_LABEL = re.compile(r"^label_[0-9A-F]+:", re.M)
RE_RET = re.compile(r"^\s+return;", re.M)
RE_GOTO = re.compile(r"\bgoto label_")
RE_PC = re.compile(r"^\s+ctx->pc = 0x[0-9A-F]+u;", re.M)
RE_NOTE = re.compile(r"\btls_store_note\(")
RE_WRITE = re.compile(r"\bmem_write(?:8|16|32|64)\(")
RE_READ = re.compile(r"\bmem_read(?:8|16|32|64)\(")
RE_CALLCHUNK = re.compile(r"\bfunc_[0-9A-F]{8}\(ctx\);")
RE_DOWNC = re.compile(r"ctx->downcount -=")


def main() -> int:
    files = sorted(CHUNK_DIR.glob("*.c"))
    if not files:
        print(f"no chunks in {CHUNK_DIR}")
        return 1
    tot = dict(labels=0, ret=0, goto=0, pc=0, note=0, write=0, read=0, chunkcall=0, downc=0, bytes=0)
    for f in files:
        text = f.read_text(encoding="utf-8", errors="replace")
        tot["bytes"] += len(text)
        tot["labels"] += len(RE_LABEL.findall(text))
        tot["ret"] += len(RE_RET.findall(text))
        tot["goto"] += len(RE_GOTO.findall(text))
        tot["pc"] += len(RE_PC.findall(text))
        tot["note"] += len(RE_NOTE.findall(text))
        tot["write"] += len(RE_WRITE.findall(text))
        tot["read"] += len(RE_READ.findall(text))
        tot["chunkcall"] += len(RE_CALLCHUNK.findall(text))
        tot["downc"] += len(RE_DOWNC.findall(text))

    blocks = tot["ret"] + tot["goto"]
    print(f"chunks                : {len(files)}")
    print(f"C source              : {tot['bytes'] / 1e6:.1f} MB")
    print(f"instructions (labels) : {tot['labels']:,}")
    print(f"block exits           : {blocks:,}  ({tot['ret']:,} return -> chassis, {tot['goto']:,} goto local)")
    if blocks:
        print(f"instructions / block  : {tot['labels'] / blocks:.2f}")
    print(f"return-to-chassis     : {100.0 * tot['ret'] / max(blocks, 1):.1f}% of block exits")
    print(f"pc materialisations   : {tot['pc']:,}  ({100.0 * tot['pc'] / max(tot['labels'], 1):.1f}% of instructions)")
    print(f"store notes           : {tot['note']:,}  (mem writes {tot['write']:,})")
    print(f"memory reads          : {tot['read']:,}")
    print(f"direct cross-chunk calls emitted: {tot['chunkcall']:,}")
    print(f"downcount decrements  : {tot['downc']:,}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
