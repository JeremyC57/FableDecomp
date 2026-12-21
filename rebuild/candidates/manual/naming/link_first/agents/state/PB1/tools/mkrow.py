#!/usr/bin/env python3
"""mkrow.py SRC KIT ADDR NOTE : copy SRC to kits/KIT/src/ADDR.cpp with the NOTE (one paragraph, wrapped to // lines) after the Leaf line."""
import sys, textwrap, os
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'
src, kit, a, note = sys.argv[1:5]
L = open(src).read().splitlines()
w = textwrap.wrap(note, 136)
nl = ['// ' + w[0]] + ['//   ' + x for x in w[1:]]
i = next(k for k, l in enumerate(L) if l.startswith('// Leaf:'))
L = L[:i+1] + nl + L[i+1:]
d = S+'/p9_pb1/kits/%s/src' % kit; os.makedirs(d, exist_ok=True)
open(d + '/%s.cpp' % a, 'w').write('\n'.join(L).rstrip('\n'))
print('wrote', d + '/%s.cpp' % a)
