# mk.py : e/ROW.cpp of all 78 rows from the landed comments, u/unit.cpp, u/upd.cpp
import re,subprocess,os
W='/tmp/claude-0/s/912842151751/scratchpad/wt_cb2_h'; K='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_KRAKEN_1/'; H='00923cd0'; UPD='00924c70'
sh=lambda *a: subprocess.check_output(['git','-C',W]+list(a)).decode('latin-1')
rows=open(K+'rows.txt').read().split(); PATH={a:sh('ls-files','rebuild/src/compiled/*/*_%s.cpp'%a).strip() for a in rows}
INC='#include "../src/compiled/%s"\n'%PATH[H].split('src/compiled/')[1]; unit=open(K+'u/unit.cpp').read(); A='CCreatureAction_Kraken'
EM={}
for l in open(K+'u/eq.txt'):
    if l.startswith('== '): a=l.split()[1]
    elif re.match(r'\?\S+ \d+ EQ',l): EM.setdefault(a,re.sub(r'\?A0x[0-9a-f]{8}','?A0x',l.split()[0]))
T=dict(l.split() for l in open(K+'tables.txt'))
FAM='// File: the class is private to one source file: the anonymous namespace of ai_state_group_kraken_attack.obj (Ego_r.pdb; ?A0xe2035276 in Ego_r, FableWin and Ego_d.pdb,\n//   ?A0x29922355 in the RTTI of Fable.exe).'
DROP=[r'// Plan phase [23][^\n]*\n',r'// Grade: landed[^\n]*\n//        13\.10[^\n]*\n',r'// Naming \(NF442 gen[\s\S]*?\(was \?SetCurrentAction[^\n]*\n',r'// Name fix \(agentNF7[^\n]*\n',r'// Port \(NF98[\s\S]*?SETHEADTRACKING_INLINE\)\.\n',
 r'// Device:[^\n]*\n',r'// Header debt:[^\n]*\n',r'// Model:[^\n]*\n',r'// Header overlays[\s\S]*?IMMUNETOATTACK\.\n',r'// The anonymous-namespace action classes of retail[\s\S]*?has it\.\n',r'// CX1 \(link-first[\s\S]*?defines it so\)\.\n',r'// Flags: none\n',r'//[ \t]*\n',r'// Leaf:[^\n]*\n',
 r'// Layout: Kraken active header quarantined[^\n]*\n',r' plus a same-TU noinline\n//   CInterfaceMap::LowerBound stand-in \(GOTCHAS chunk 240\) that lets the kraken share the 0xE2 key word \(sub esp,120h\)']
REP=[('so the Leaf line stops at ?A0x.','so the Leaf line leaves its digits out.'),('(CThingCreatureBase*, CThing*, long, const CSoundPair&)','(CThingCreatureBase&, CThing&, long, const CSoundPair&)'),('takes the owner, the thing,','takes the creature, the target,'),('takes the owner, the action code','takes the creature, the action code'),
 ('CCreatureAction_KrakenLowChargeLoop(CThingCreatureBase*, CThing*, long)','CCreatureAction_KrakenLowChargeLoop(CThingCreatureBase&, CThing&, long)'),('(CThingCreatureBase*, CThing*) @ 0x00925560','(CThingCreatureBase&, CThing&) @ 0x00925560'),
 ('CCreatureAction_KrakenHighAttackLoop(CThingCreatureBase*, CThing*, long,','CCreatureAction_KrakenHighAttackLoop(CThingCreatureBase&, CThing&, long,'),('CCreatureAction_KrakenHighAttackOutOf(CThingCreatureBase*)','CCreatureAction_KrakenHighAttackOutOf(CThingCreatureBase&)'),
 ('CBase_0062f3b0::CBase_0062f3b0(const CBase_0062f3b0&)','CCombatActionBase::CCombatActionBase(const CCombatActionBase&)'),(' Member types are not recoverable\n// beyond their size (`long` / `unsigned char`).',''),
 (' Engine header CCombatAction_StabThing.h is for the PDB build (base 0x12c v\n// retail 0x114), so the layout is modelled locally.',''),
 (' No engine header exists for the\n//   anonymous-namespace class, and engine/CCreatureActionBase.h flattens the vptr into a data member, so the base chain\n//   is the landed CCreatureAction_TentacleStrikeLoop::Clone model (0x008CFB70) over the same offsets.',''),(' Anonymous leaf uses documented unique prefix.',''),('function @ 0x0000','function @ 0x00')]
for a in rows:
    t=sh('show','HEAD:'+PATH[a]); m=re.match(r'(?://[^\n]*\n)*',t); s=m[0]
    for d in DROP: s=re.sub(d,'',s)
    for x,y in REP: s=s.replace(x,y)
    c=s.rstrip('\n').split('\n') if s.strip() else []
    e=EM.get(a,'?Update@CAIStateGroup_KrakenAttack@@MAEXXZ')
    if e.startswith('??_G'): n=re.search(r'\?\?_G(\w+)@',e)[1]; c=['// %s, the scalar deleting destructor -- the compiler makes it: ~CCombatActionBase 0x0062E900 is called in place of the implicit destructor, then operator delete when bit 0 is set'%n,'// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, 30 bytes, slot 0 of the class table %s.'%(a.upper(),T[n])]
    if e.startswith('??0'):
        c[0]=c[0].replace('(CThingCreatureBase*, CThing*, long, bool)','(CThingCreatureBase& creature, CThing& target, long loopNum, bool interrupt)').replace('(CThingCreatureBase*, CThing*, long)','(CThingCreatureBase& creature, CThing& target, long loopNum)').replace('(CThingCreatureBase*, CThing*)','(CThingCreatureBase& creature, CThing& target)').replace('(CThingCreatureBase*)','(CThingCreatureBase& creature)').replace('(owner, thing,','(creature, target,').replace('(owner, target,','(creature, target,').replace('(owner, ','(creature, ')
    c.insert(1,'// Leaf: '+e); 
    if a==UPD: c.append('// Actions: the classes of the file\'s anonymous namespace (ai_state_group_kraken_attack.obj, ?A0xe2035276 in Ego_r, FableWin and Ego_d.pdb); their functions are the unit included below.'); b=open(K+'u/upd.cpp').read().replace('#include "unit.cpp"\n',INC)
    elif a==H: c.append(FAM); b='// TU: this row holds every landed function of that namespace, in the order of Fable.exe; the other rows of the family include it and add no code.\n'+unit
    else: c.append(FAM); b='// TU: thin row of 0x%s, which holds the functions of the namespace. No code of its own.\n'%H.upper()+INC
    open(K+'e/%s.cpp'%a,'w').write('\n'.join(c)+'\n'+b)
print(len(rows),len(EM))
