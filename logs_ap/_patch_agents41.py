p = 'AGENTS.md'
s = open(p, encoding='utf-8').read()
old = 'runner **`506A7DFA…`** (also `17388FD2`'
new = 'runner **`AA57FE31…`** (also `506A7DFA`/`17388FD2`'
assert old in s, 'AGENTS runner clause not found'
s = s.replace(old, new, 1)
open(p, 'w', encoding='utf-8', newline='').write(s)
print('AGENTS updated, bytes:', len(s.encode('utf-8')))
