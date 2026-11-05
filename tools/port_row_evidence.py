"""Which manifest rows actually RAN in a gate/check log, and how often.

The definition of done asks that **every new row be dispatched at least once**, and the two sources of that
evidence are `[NativePiece] <pc> <n> call(s)` (the per-pc list `tls_native_piece_summary` prints) and
`[NativeLedger] 0x<pc> probe=<n>` (the charge ledger). This script pairs them with the manifest so a batch's
acceptance quote is one command instead of a hand search.

    python tools/port_row_evidence.py logs_ap/gate_apdi2.log.a1
    python tools/port_row_evidence.py logs_ap/gate_apdi2.log.a1 --all

With no argument it reads the newest `logs_ap/gate_*.log.a1`. `--all` lists every row, not just the yield rows
and the never-dispatched ones.
"""
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    show_all = '--all' in sys.argv[1:]
    if args:
        log_path = pathlib.Path(args[0])
    else:
        cands = sorted((ROOT / 'logs_ap').glob('gate_*.log.a1'))
        if not cands:
            print('no logs_ap/gate_*.log.a1 - pass a log path')
            return 2
        log_path = cands[-1]
    log = log_path.read_text(encoding='utf-8', errors='replace')

    piece = {int(m.group(1), 16): int(m.group(2))
             for m in re.finditer(r'\[NativePiece\]\s+0x([0-9A-Fa-f]{8})\s+(\d+) call', log)}
    ledger = {int(m.group(1), 16): int(m.group(2))
              for m in re.finditer(r'\[NativeLedger\]\s+0x([0-9A-Fa-f]{8})\s+probe=(\d+)', log)}
    charge = re.search(r'\[NativeCharge\].*?(\d+) loop yield\(s\), charged (\d+)', log)
    rows, yields, rets = [], [], []
    for line in (ROOT / 'port' / 'native' / 'manifest.tsv').read_text(encoding='utf-8').splitlines():
        if line.startswith('#') or not line.strip():
            continue
        f = line.split()
        pc = int(f[0], 16)
        rows.append(pc)
        if len(f) >= 5 and 'yield:' in f[4]:
            yields.append((pc, len(f[4].split(','))))
        elif len(f) >= 5 and f[4].lower().startswith('ret:'):
            rets.append(pc)

    def calls(pc):
        return piece.get(pc, ledger.get(pc, 0))

    print('log: %s' % log_path)
    print('manifest: %d row(s); %d with `yield:` atoms; %d with `ret:<off>`'
          % (len(rows), len(yields), len(rets)))
    if charge:
        print('loop yields in the run: %s, charged %s block(s) each'
              % (charge.group(1), charge.group(2)))
    never = [pc for pc in rows if calls(pc) == 0]
    print('rows with NO dispatch in this run: %s'
          % (', '.join('%08X' % p for p in sorted(never)) if never else 'none'))
    for label, group in (('yield rows', [p for p, _ in yields]), ('returning pieces', rets)):
        if not group:
            continue
        c = sorted(((calls(p), p) for p in group))
        print('%s: %d total call(s); min %d (0x%08X), max %d (0x%08X)'
              % (label, sum(n for n, _ in c), c[0][0], c[0][1], c[-1][0], c[-1][1]))
    if show_all:
        print('every row:')
        for pc in rows:
            print('  0x%08X  %9d call(s)' % (pc, calls(pc)))
    return 1 if never else 0


if __name__ == '__main__':
    sys.exit(main())
