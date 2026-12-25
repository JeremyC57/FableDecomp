import glob,re,os
S='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/'
import sys
for K in 'C_ACTION_11 C_ACTION_7 C_ACTION_3 C_ACTION_2 C_ACTION_8 C_ACTION_9 C_ACTION_10'.split():
    c=0
    for f in sorted(glob.glob(S+K+'/e/*.cpp')):
        t=open(f,newline='').read(); o=t; a=f[-12:-4]
        own=[h for h in re.findall(r'#include "engine/(\w+)\.h"',t) if h not in('CThingCreatureBase','CThing','CThingObject','CCreatureActionBase','CCombatActionBase','CExpressionDef','CSoundPair')]
        H='engine/%s.h'%own[-1] if own else None
        t=re.sub(r'\bCBase_(0062f3b0|00857e40)\b','CCombatActionBase',t)
        if re.search(r'^ *(class|struct) \w+( *:[^{;]*)?\{',t,re.M) is None and H:
            t=t.replace('Local model: the generated engine headers carry the flattened Ego_r layout.','Class: %s.'%H)
            t=re.sub(r'Local model \(the generated(\r?\n)//   engine headers carry the flattened Ego_r layout\)\.',lambda m:'Class:'+m.group(1)+'//   '+H+'.',t)
            t=t.replace('Local model: no engine/ header exists for these.','Class: %s.'%H)
            t=t.replace('No engine header exists for this class; the retail','Class: %s; the retail'%H)
            t=t.replace('no engine header exists for this class.','class: %s.'%H)
            t=re.sub(r"Local polymorphic partial views \(the engine headers of this chain, where they exist, are Ego_r layouts(\r?\n)//   with the vptr as a data word\); the class",lambda m:'Classes: '+H+m.group(1)+'//   and the headers of its bases; the class',t)
            t=t.replace('// Layout (retail, local model):','// Layout (retail):').replace("so `this` is modelled locally at +0x114 / +0x118 / +0x120.","so here they are +0x114 / +0x118 / +0x120.")
        t=re.sub(r'(mov eax,\[edi\+0x11c\]) ; (mov \[esi\+0x11c\],eax) ; pop edi',r'\1 ; pop edi ; \2',t) if a in('0097b620','0097cab0') else t
        assert t.count('\n')==o.count('\n')
        if t!=o:
            for x,y in zip(o.split('\n'),t.split('\n')):
                if x!=y:
                    assert x.lstrip().startswith('//') or '//' in x,(a,x); c+=1
                    if len(sys.argv)>1: print(K,a,y[:200])
            open(f,'w',newline='').write(t)
    print(K,'lines',c)
