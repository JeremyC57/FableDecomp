#!/usr/bin/env python3
# anontab.py DIR ADDR...: class tables of scaffolding classes (anonymous namespace) in trial objects; gate step 6 stops on them. Cure: __declspec(novtable) on the scaffolding class.
import sys,re
D=sys.argv[1]; n=0
for a in sys.argv[2:]:
    try: b=open(f'{D}/{a}.obj','rb').read()
    except OSError: continue
    for s in sorted(set(re.findall(rb'\?\?_7[^\0]*?\?A0x[0-9a-f]{8}[^\0]*?6B@',b))): n+=1; print('ANONTAB',a,s.decode()[:120])
print('anontab:',n,'tables of scaffolding classes, wanted 0')
