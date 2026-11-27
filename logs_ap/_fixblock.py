p='DEEPSEEK_HARNESS_HANDOVER.md'
lines=open(p,encoding='utf-8').read().split('\n')
# locate the stale block: from the OLD '1. STATE' (the one mentioning 65 182 B) to the OLD '7. FILES' (nav_mdraw1)
start=None; end=None
for i,l in enumerate(lines):
    if start is None and l.startswith('> **1. STATE.**') and '65 182 B' in l:
        start=i
    if start is not None and l.startswith('> **7. FILES.**') and 'nav_mdraw1.log' in l:
        end=i; break
print('stale block lines', start+1, '..', end+1)
assert start is not None and end is not None and end>start
print('first:', lines[start][:80])
print('last :', lines[end][:80])
del lines[start:end+1]
open(p,'w',encoding='utf-8',newline='\n').write('\n'.join(lines))
print('removed', end-start+1, 'lines')
