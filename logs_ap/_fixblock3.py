p='DEEPSEEK_HARNESS_HANDOVER.md'
lines=open(p,encoding='utf-8').read().split('\n')
# collapse the duplicated empty quote line at the end of the block (index 26 and 27 -> line 27/28)
assert lines[26]=='>' and lines[27]=='>' and lines[28]==''
del lines[27]
open(p,'w',encoding='utf-8',newline='\n').write('\n'.join(lines))
print('collapsed; block now ends at line 27')
