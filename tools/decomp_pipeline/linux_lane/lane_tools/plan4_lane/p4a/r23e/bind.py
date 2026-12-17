#!/usr/bin/env python3
# bind.py WT BINDER OUTDIR 'ADDR=desc' ... : replace the binder's local CTCEntityEvents GetEvent overload(s) by the const member template
import re, sys, os, glob
WT, B, OUT = sys.argv[1:4]; inst = sys.argv[4:]
src = glob.glob(f'{WT}/rebuild/src/compiled/00/{B[2:4]}/*_{B}.cpp')[0]
t = open(src, newline='').read(); nl = '\r\n' if '\r\n' in t else '\n'
L = t.split(nl)
cs = [i for i, l in enumerate(L) if l.startswith('class CTCEntityEvents {')]; assert len(cs) == 1, cs
ce = cs[0]
while L[ce] != '};': ce += 1
blk = L[cs[0]+1:ce]
assert all(('GetEvent' in l) or l.startswith('        ') or l.startswith('                  ') for l in blk), blk
decl = ['    // P4A round 23 (GetEvent unit): the const member template Ego_r.pdb / FableWin.pdb ??$GetEvent@..@CTCEntityEvents@@QBE_N..@Z,',
        '    // was a non-template overload; the call deduces the instance: ' + ', '.join(inst) + '.',
        '    template <class TEvent, class TFilter> bool GetEvent(TEvent** out, const TFilter& filter) const;']
L = L[:cs[0]+1] + decl + L[ce:]
os.makedirs(OUT, exist_ok=True)
open(os.path.join(OUT, os.path.basename(src)), 'w', newline='').write(nl.join(L))
print(B, os.path.basename(src))
