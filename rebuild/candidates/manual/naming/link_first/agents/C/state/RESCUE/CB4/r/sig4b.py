"""second pass over in/C_SIG_4/src: the 26 derived constructors whose own signature still has pointers take the references of the PDBs; 00857f30 fixed"""
import re
D='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/in/C_SIG_4/src/'
TT='00855af0 008b84a0 008b8500 008bb0b0 008bb130 008c27b0 008c39a0 008c7390 008c9cc0 008ca7c0 008cccd0 008e45b0 008e46d0 009082d0 00976f30 0097c760 0097c830 0097c920'.split()  # both references are to CThingCreatureBase
T='008c94d0 00925330 00925440 009254c0 00925560 009255e0 00925700 009702d0'.split()                                                                                     # the second is a CThing
for r in TT+T:
    t=open(D+r+'.cpp').read(); two='CThingCreatureBase' if r in TT else 'CThing'
    m=re.search(r'^(CCreatureAction_\w+)::\1\(CThingCreatureBase\* (\w+), CThing\* (\w+)',t,re.M); assert m,r; c,a,b=m[1],m[2],m[3]
    n=len(re.findall(re.escape(c)+r'\(CThingCreatureBase\* (\w+), CThing\* (\w+)',t)); assert n==2,(r,n)
    t=re.sub(re.escape(c)+r'\(CThingCreatureBase\* (\w+), CThing\* (\w+)',lambda x:f'{c}(CThingCreatureBase& {x[1]}, {two}& {x[2]}',t)
    i=re.search('^'+re.escape(f'{c}::{c}('),t,re.M).start(); h,q=t[:i],t[i:]; j=q.index('{'); 
    q=q.replace(f'*{a}',a).replace(f'*{b}',(f'reinterpret_cast<CThing&>({b})' if two!='CThing' else b)).replace(f'{a}->',f'{a}.').replace(f'{b}->',f'{b}.')
    if r in TT:
        k=re.search(r'^(class|struct) CThingCreatureBase[^\n]*\n',h,re.M); assert k,r
        if ';' not in k[0]: print('full class',r,k[0])
    open(D+r+'.cpp','w').write(h+q)
p=D+'00857f30.cpp'; t=open(p).read(); t=t.replace('CCreatureActionBase(*owner, sound','CCreatureActionBase(owner, sound').replace('CIntelligentPointer(target)','CIntelligentPointer(&target)'); open(p,'w').write(t if t.endswith('\n') else t+'\n')

import subprocess,glob
W='/tmp/claude-0/s/912842151751/scratchpad/wt_cb4_t/'
def ed(r,*prs):
    try: t=open(D+r+'.cpp').read()
    except FileNotFoundError: t=open(glob.glob(W+f'rebuild/src/compiled/*/*/*_{r}.cpp')[0]).read()
    for a,b in prs: assert t.count(a)==1,(r,a,t.count(a)); t=t.replace(a,b)
    open(D+r+'.cpp','w').write(t)
ed('008c8c30',('CCreatureAction_BanditKingStuck(CThingCreatureBase* owner, CThing* target,','CCreatureAction_BanditKingStuck(CThingCreatureBase& owner, CThing& target,'),('CCreatureAction_BanditKingStuck(owner, target, stuckLoops','CCreatureAction_BanditKingStuck(*owner, *target, stuckLoops'))
ed('008c8f70',('CCreatureAction_BanditKingStuck(CThingCreatureBase* owner, CThing* target,','CCreatureAction_BanditKingStuck(CThingCreatureBase& owner, CThing& target,'),('CCreatureAction_BanditKingStuck(creature, target, TimesToLoop','CCreatureAction_BanditKingStuck(*creature, *target, TimesToLoop'))
ed('008df510',('CCreatureAction_ScorpionTailWithdraw(CThingCreatureBase* creature, CThing* target);','CCreatureAction_ScorpionTailWithdraw(CThingCreatureBase& creature, CThingCreatureBase& target);'),('CCreatureAction_ScorpionTailWithdraw(PCreature, PTarget.GetPItem())','CCreatureAction_ScorpionTailWithdraw(*PCreature, *reinterpret_cast<CThingCreatureBase*>(PTarget.GetPItem()))'))
