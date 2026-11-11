"""AP-EX: split the link's remaining undefined symbols into CODE and DATA from the TREE ITSELF.

The name is not enough: `IpcBufferHi_8087FC68` is data, `PlayRecordCallback_805F7050` is a callback
and `dtor_80084684` is a destructor, and all three carry an address. The tree knows the difference -
a code symbol is CALLED (`name(`) and a data symbol is only ever referenced (`&name`, `name[`, ...) -
so this reads every generated unit and classifies the symbol by how it is used. That decides, per
symbol, whether the next layer is "provide the code" or "place the data", which is the whole Phase 1
work list.
"""
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
SRC = ROOT / 'port' / 'generated' / 'c_only_be'


def main():
    if len(sys.argv) < 2:
        print('usage: python tools/port_link_split.py <undefined-symbols.txt>')
        return 2
    names = [l.strip() for l in pathlib.Path(sys.argv[1]).read_text(encoding='utf-8').splitlines()
             if l.strip()]
    text = []
    for p in sorted(SRC.glob('*.c')):
        text.append(p.read_text(encoding='utf-8', errors='replace'))
    blob = '\n'.join(text)
    called, referenced, neither = [], [], []
    for n in names:
        esc = re.escape(n)
        is_called = re.search(r'\b' + esc + r'\s*\(', blob) is not None
        is_used = re.search(r'\b' + esc + r'\b', blob) is not None
        if is_called:
            called.append(n)
        elif is_used:
            referenced.append(n)
        else:
            neither.append(n)
    print('undefined symbols: %d' % len(names))
    print('  CALLED as a function (needs CODE): %d' % len(called))
    print('  only REFERENCED (data: place at its address): %d' % len(referenced))
    print('  not in the tree at all: %d' % len(neither))
    data_addr = [n for n in referenced if re.search(r'^lbl_([0-9A-F]{8})$', n)]
    data_named = [n for n in referenced if n not in data_addr]
    print('    of the referenced: %d are lbl_<addr> ; %d carry another name' % (len(data_addr), len(data_named)))
    for n in data_named[:12]:
        print('      data, non-lbl: %s' % n)
    for n in neither[:6]:
        print('      absent: %s' % n)
    return 0


if __name__ == '__main__':
    sys.exit(main())
