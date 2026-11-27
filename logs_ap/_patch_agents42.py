p = 'AGENTS.md'
s = open(p, encoding='utf-8').read()
old = 'runner **`AA57FE31…`** (also `506A7DFA`/`17388FD2`/`4A52C286`/`3C47D520`/`BB19DC40`/`BE13614E`), gate PASS 1 each. Next: the PLACE (§27cn 35-40). |'
new = ('runner **`AA57FE31…`** (also `506A7DFA`/`17388FD2`/`4A52C286`/`3C47D520`/`BB19DC40`/`BE13614E`), gate PASS 1 each. '
       '**And the TARGET is excluded too (§27cn 42)**: with the passage as leg 2, from the wall\'s throw at `(135.8,-513.1)` (84 u at '
       'bearing 148 — `drive6`\'s line) the law walks **46.5 u at 49.5 back to the WALL**, legs **1/9**, leg 2 times out 186.6 u away, '
       'end the anchor; `ly=` verified on all 10 000 rows. **Six stick shapes and three target shapes, one axis: the walk direction is '
       'the ARRIVAL state.** Next: a ROUTE that walks him in along 142 or 280 (§27cn 35-42). |')
assert old in s, 'AGENTS clause not found'
s = s.replace(old, new, 1)
open(p, 'w', encoding='utf-8', newline='').write(s)
print('AGENTS bytes:', len(s.encode('utf-8')))
