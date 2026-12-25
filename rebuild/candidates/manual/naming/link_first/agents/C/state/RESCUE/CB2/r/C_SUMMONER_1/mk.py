# mk.py : e/ROW.cpp of all 19 rows from the landed comments, u/unit.cpp, u/upd1.cpp, u/upd2.cpp
import re,subprocess,os
W='/tmp/claude-0/s/912842151751/scratchpad/wt_cb2_h'; K='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_SUMMONER_1/'; H='00970240'
sh=lambda *a: subprocess.check_output(['git','-C',W]+list(a)).decode('latin-1')
rows=open(K+'rows.txt').read().split(); PATH={a:sh('ls-files','rebuild/src/compiled/*/*_%s.cpp'%a).strip() for a in rows}
A='CCreatureAction_Summoner'; N=A.join
INC='#include "../src/compiled/%s"\n'%PATH[H].split('src/compiled/')[1]
unit=open(K+'u/unit.cpp').read(); fun=dict(l.rstrip('\n').split('\t') for l in open(K+'FUN.tsv'))
CLS={'LightningIdle':'0x0129708C','Charge':'0x012971EC','ChargeSuccess':'0x0129733C'}
C2='CThingCreatureBase& creature'; T2=C2+', CThing& target'
FIRST={'00970240':(A+'LightningIdle::'+A+'LightningIdle(%s)'%C2,'the base CCombatActionBase(creature, 50, an empty CSoundPair), then this class\'s vtable'),
'009702d0':(A+'Charge::'+A+'Charge(%s)'%T2,'the base CCombatActionBase(creature, target, 150, an empty CSoundPair), then this class\'s vtable'),
'00970370':(A+'ChargeSuccess::'+A+'ChargeSuccess(%s)'%C2,'the base CCombatActionBase(creature, 150, an empty CSoundPair), then this class\'s vtable')}
DD={'00970470':'LightningIdle','00970490':'Charge','009704b0':'ChargeSuccess'}
EM={}   # address -> emitted symbol without the ?A0x number (u/eq.txt)
for l in open(K+'u/eq.txt'):
    if l.startswith('== '): a=l.split()[1]
    elif re.match(r'\?\S+ \d+ EQ',l): EM.setdefault(a,re.sub(r'\?A0x[0-9a-f]{8}','?A0x',l.split()[0]))
leaf=lambda a: EM[a]
FAM='// File: the class is private to one source file: the anonymous namespace of ai_state_group_summoner_lightning_attack.obj (Ego_r.pdb; ?A0x0ef6cb01 in Ego_r, FableWin and\n//   Ego_d.pdb, ?A0xe09fd86b in the RTTI of Fable.exe).'
def com(a,t):
    c=[]
    for l in t.split('\n'):
        if l.startswith('//'): c.append(l)
        elif l.strip() and c: break
    out=[]; skip=False
    for l in c:
        if l.startswith('// Leaf:') or l.startswith('// Model:') or l.startswith('// Header debt:'): continue
        if l.startswith('// Grade:'): skip=True; continue
        if skip: skip=False; continue
        if l.strip()=='//': continue
        out.append(l)
    return out
os.makedirs(K+'e',exist_ok=True)
for a in rows:
    t=sh('show','HEAD:'+PATH[a])
    if a in ('0096fcd0','0096ff10'):
        c=[l for l in t.split('\n')]; c=c[:next(i for i,l in enumerate(c) if not l.startswith('//'))]
        s='\n'.join(c)+'\n'; R=[('GetPWorld @','GetWorld @'),('GetWorldFrame','GetFrame')]
        if a=='0096ff10': R+=[('start the charge-into action','start the charge action'),('play the charge-strike (live target) or charge-out-of action','play the charge-success action, with the target when it lives'),('CCreatureAction_SummonerChargeInto, vtable','CCreatureAction_SummonerCharge, vtable'),('CCurrentAction::GetActionCode','CCreatureActionBase::GetActionID'),('CCreatureAction_SummonerChargeOutOf ctors','CCreatureAction_SummonerChargeSuccess ctors'),('ChargeReach +0x44, ChargeDelay +0x48','ChargeRangeAttackInterrupt +0x44, ChargeSecondsToWaitBeforeReuse +0x48'),('inlined GetInterface 0x36','inlined GetTC, key 0x36'),
            ('// Plan phase 4','@DEL'),('PBrain->PCreature` at the loop head and in the reached block','PBrain->PCreature` at the loop head and in the reached block')]
        else: R+=[('play the ground-smash out-of action','play the lightning-idle action'),('the ground-smash out-of action ctor @ 0x00970240 (unlabelled)','CCreatureAction_SummonerLightningIdle ctor @ 0x00970240'),('is a NAMED long','is a NAMED EAIActionReturn'),('byte +0x1c8 bit 1 (retail), CSummonerDef +0x38 the lightning delay (retail)','byte +0x1c8 bit 1 AISuspended, CSummonerDef +0x38 LightningSecondsToWaitBeforeReuse'),('`if (result != 1) continue;','`if (result != AI_ACTION_TERMINATE_PROCESS) continue;'),('`*p` for `p`, the same pointer,','the creature\'s reference, the same pointer,')]
        for x,y in R:
            if y=='@DEL': continue
            assert x in s,(a,x); s=s.replace(x,y)
        s=''.join(l+'\n' for l in s.rstrip('\n').split('\n') if not re.match(r'// (Plan phase|Name fix|Naming \(NF459)',l) and not l.startswith('//   now the Ego_r.pdb + FableWin.pdb ?SetAsInDanger') and not l.startswith('//   the reference and the enum push'))
        if a=='0096ff10': s=re.sub(r'// Shape: the creature is read DIRECTLY[\s\S]*?action temp\'s lea\)\.\n','',s)
        s=s.replace('// Link-first','// Actions: the classes of the file\'s anonymous namespace (?A0x0ef6cb01 in Ego_r, FableWin and Ego_d.pdb); their functions are the unit included below.\n// Link-first',1)
        u=open(K+('u/upd1.cpp' if a=='0096fcd0' else 'u/upd2.cpp')).read().replace('#include "unit.cpp"\n',INC); open(K+'e/%s.cpp'%a,'w').write(s+u); continue
    c=com(a,t)
    if a in DD: c=['// %s%s, the scalar deleting destructor -- the compiler makes it: ~CCombatActionBase 0x0062E900 is called in place of the implicit destructor, then operator delete when bit 0 is set'%(A,DD[a]),'// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, 30 bytes, slot 0 of the class table %s.'%(a.upper(),CLS[DD[a]])]
    elif a in FIRST: c[0]='// %s -- %s'%FIRST[a]
    c[0]=c[0].replace(" [in the anonymous namespace]",'')
    c=[l.replace('takes the owner, the thing,','takes the creature, the target,').replace('takes the owner, the action code','takes the creature, the action code') for l in c]
    c=[l.replace('so the Leaf line stops at ?A0x.','so the Leaf line leaves its digits out.') for l in c]
    c.insert(1,'// Leaf: '+leaf(a)); c.append(FAM)
    if a==H: b='// TU: this row holds every landed function of that namespace, in the order of Fable.exe; the other rows of the family include it and add no code.\n'+unit
    else: b='// TU: thin row of 0x%s, which holds the functions of the namespace. No code of its own.\n'%H.upper()+INC
    open(K+'e/%s.cpp'%a,'w').write('\n'.join(c)+'\n'+b)
print(len(rows))
