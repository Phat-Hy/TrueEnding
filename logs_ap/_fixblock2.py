p='DEEPSEEK_HARNESS_HANDOVER.md'
lines=open(p,encoding='utf-8').read().split('\n')
new_state=old_state=None; end=None
for i,l in enumerate(lines):
    if l.startswith('> **1. STATE.**'):
        if new_state is None and 'aedb0319' in l: new_state=i
        elif new_state is not None and old_state is None and 'd8a2f38c' in l: old_state=i
    if old_state is not None and l.startswith('> **7. FILES.**') and 'memdump_f{5000' in l:
        end=i; break
print('new state line', new_state+1, '| stale block', old_state+1, '..', (end or -1)+1)
assert new_state is not None and old_state is not None and end is not None and end>old_state
print('stale first:', lines[old_state][:70])
print('stale last :', lines[end][:70])
del lines[old_state:end+1]
open(p,'w',encoding='utf-8',newline='\n').write('\n'.join(lines))
print('removed', end-old_state+1, 'lines')
