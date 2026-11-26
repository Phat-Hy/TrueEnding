import re

p = 'recomp/replacements.c'
s = open(p, encoding='utf-8').read()

a = s.count('s_nav_pf_str_left = s_nav_pf_straight;')
b = s.count('s_nav_pf_str_left = s_nav_flip_str;')
s = s.replace('s_nav_pf_str_left = s_nav_pf_straight;',
              's_nav_pf_str_left = s_nav_pf_straight;\n                            s_nav_pf_str_armed = s_nav_pf_straight;')
s = s.replace('s_nav_pf_str_left = s_nav_flip_str;',
              's_nav_pf_str_left = s_nav_flip_str;\n                s_nav_pf_str_armed = s_nav_flip_str;')
before = s.count('px, pz, s_nav_pf_straight,')
s = s.replace('px, pz, s_nav_pf_straight,', 'px, pz, s_nav_pf_str_armed,')
open(p, 'w', encoding='utf-8', newline='').write(s)
print('armed sites patched:', a, b, '| print patched:', before, '| armed refs now:', s.count('s_nav_pf_str_armed'))
