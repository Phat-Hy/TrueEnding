"""cr0_apply.py - apply the lazy-CR0 insertions from an EXPLICIT plan (5c.46 AP-ET).

AP-EP's trap is the reason this exists: a write placed by matching text can land inside a brace-less
`if`/`for` and silently make a statement unconditional. So the plan names, per row, the FILE and the
exact existing LINE TEXT each edit replaces (and its 1-based line number), and this tool refuses the
whole file if any anchor does not match byte for byte. Nothing is placed by pattern search.

    python docs/apdz_tools/cr0_apply.py docs/apdz_tools/cr0_insert_plan.py [--write]

Without --write it only checks every anchor and prints the diff summary. The record it writes
(logs_ap/cr0_apply_record.json) holds each row's before/after SHA-256 so the pass can be audited.
"""
import hashlib
import importlib.util
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


def load_plan(path):
    spec = importlib.util.spec_from_file_location('plan', path)
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod.PLAN


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        return 2
    write = '--write' in sys.argv
    plan = load_plan(sys.argv[1])
    record = []
    bad = 0
    for entry in plan:
        path = ROOT / entry['file']
        text = path.read_text(encoding='utf-8')
        lines = text.split('\n')
        before = hashlib.sha256(text.encode()).hexdigest()[:16]
        # anchor check first, on the ORIGINAL numbering, for every edit
        errs = []
        for e in entry['edits']:
            n = e['line']
            if n < 1 or n > len(lines):
                errs.append('line %d out of range' % n)
            elif lines[n - 1] != e['expect']:
                errs.append('line %d does not match its anchor:\n   have: %r\n   want: %r'
                            % (n, lines[n - 1], e['expect']))
        if entry.get('include') and entry['include'] not in text:
            anchor = entry.get('include_after')
            hit = [i + 1 for i, l in enumerate(lines) if l == anchor]
            if len(hit) != 1:
                errs.append('include anchor %r found %d time(s)' % (anchor, len(hit)))
        if errs:
            bad += 1
            print('FAIL 0x%08X %s' % (entry['pc'], entry['file']))
            for e in errs:
                print('   ' + e)
            continue
        if not write:
            n_ins = sum(len(e['text']) - 1 for e in entry['edits'])
            print('ok   0x%08X %s  %d edit(s), %+d line(s)' % (entry['pc'], entry['file'],
                                                               len(entry['edits']), n_ins))
            continue
        # apply bottom-up so earlier line numbers stay valid
        for e in sorted(entry['edits'], key=lambda x: -x['line']):
            lines[e['line'] - 1:e['line']] = e['text']
        if entry.get('include') and entry['include'] not in '\n'.join(lines):
            idx = next(i for i, l in enumerate(lines) if l == entry['include_after'])
            lines.insert(idx + 1, entry['include'])
        path.write_text('\n'.join(lines), encoding='utf-8', newline='\n')
        after = hashlib.sha256(path.read_text(encoding='utf-8').encode()).hexdigest()[:16]
        record.append({'pc': '0x%08X' % entry['pc'], 'file': entry['file'],
                       'before': before, 'after': after,
                       'edits': [{'line': e['line'], 'expect': e['expect'], 'text': e['text']}
                                 for e in entry['edits']]})
        print('WROTE 0x%08X %s  %d edit(s)' % (entry['pc'], entry['file'], len(entry['edits'])))
    if write:
        (ROOT / 'logs_ap' / 'cr0_apply_record.json').write_text(json.dumps(record, indent=1),
                                                                encoding='utf-8')
        print('# %d file(s) written, %d refused; record: logs_ap/cr0_apply_record.json'
              % (len(record), bad))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
