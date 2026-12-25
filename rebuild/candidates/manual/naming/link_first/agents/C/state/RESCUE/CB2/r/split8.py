# split8.py : rows of the trial kits 8, 9, 10 -> the kits to build: _8 and _10 (CCombatActionBase, two halves), _9 (CCreatureActionBase)
import re,glob,os
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/'
hs={}
for k in ('8','9','10'):
    H={os.path.basename(h) for h in glob.glob(R+'C_ACTION_%s/inc/engine/*.h'%k)}
    for f in glob.glob(R+'C_ACTION_%s/e/00*.cpp'%k): hs[os.path.basename(f)[:8]]=(k,set(re.findall(r'#include "engine/(\w+\.h)"',open(f,errors='replace').read()))&H)
late={'CCreatureAction_BlockBase.h','CCreatureAction_GenericAimProjectileWeapon.h','CCreatureAction_GenericFireProjectileWeapon.h'}
for a,(k,h) in sorted(hs.items()):
    if h&late: print('late',a,k,sorted(h&late))
print('no edited header:',[a for a in hs if not hs[a][1]])
