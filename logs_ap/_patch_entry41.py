p = 'DEEPSEEK_HARNESS_HANDOVER.md'
s = open(p, encoding='utf-8').read()
old = ('Runner **`506A7DFA…`** (the tree, 143 319 488+ B) / DLL **`5ABF3930…`**. '
       '**Every build this session was gate PASS attempt 1 at the unchanged references** — '
       '`logs_ap/gate_relstraight2.log` (**`506A7DFA`**, the log fix)')
new = ('Runner **`AA57FE31…`** (the tree) / DLL **`5ABF3930…`**. '
       '**Every build this session was gate PASS attempt 1 at the unchanged references** — '
       '`logs_ap/gate_ly.log` (**`AA57FE31`**, the `ly=` column of §27cn 41), '
       '`gate_relstraight2.log` (**`506A7DFA`**, the straight-run log fix)')
assert old in s, 'runner sentence not found'
s = s.replace(old, new, 1)
# also name the new runner in item 8's list
s = s.replace('Runners `506A7DFA` (tree) / `17388FD2` / `4A52C286`',
              'Runners `AA57FE31` (tree) / `506A7DFA` / `17388FD2` / `4A52C286`', 1)
open(p, 'w', encoding='utf-8', newline='').write(s)
print('entry block updated; AA57FE31 occurrences:', s.count('AA57FE31'))
