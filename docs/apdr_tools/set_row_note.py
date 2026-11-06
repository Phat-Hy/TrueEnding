"""5c.46 AP-DR: rewrite row 0x800A1340's note in both manifest copies (columns untouched)."""
import pathlib

ROOT = pathlib.Path(__file__).resolve().parent.parent
OLD = ('# FIXED, HELD (AP-DP): the in-block call 0x800A1898 -> 0x800A1934 SUSPENDED without writing '
       "lr and tls_native_guest_call_yield left the probe's sentinel (0x8FFFFFFC) in ctx->lr where "
       "the original's exit left the site's continuation 0x800A189C; the helper now restores saved_lr. "
       "INSTALLING IT MOVES THE GATE'S POPUP FRAME (BB30B25B) with every other reference unchanged - see AP-DP.")
NEW = ('# FIXED and ACCEPTED (AP-DR). Exact on pc, lr, stores, drain and the whole register file over '
       '31 238 calls, charged 0 blocks. Its popup move was NOT this row: an in-block callee runs with '
       "the probe's sentinel in lr, its prologue STORES it in the caller's linkage area, and a later "
       'dispatch that resumes the callee at a loop head loads it back as the return address (AP-CQ had '
       "excluded exactly those 8 bytes). With that repaired (tls_repair_oracle_lr_store) the row is "
       'timeline-neutral: 0x800A09D0 is dispatched the same number of times and the gate reaches the '
       'SAME popup frame with 1 718 and with 1 719 rows (05E45FF1), charge=ledger 43 369 338.')

for name in ('build/manifest_full.tsv', 'port/native/manifest.tsv'):
    p = ROOT / name
    text = p.read_text(encoding='utf-8')
    assert text.count(OLD) == 1, (name, text.count(OLD))
    p.write_text(text.replace(OLD, NEW), encoding='utf-8')
    print('%s: note updated' % name)
