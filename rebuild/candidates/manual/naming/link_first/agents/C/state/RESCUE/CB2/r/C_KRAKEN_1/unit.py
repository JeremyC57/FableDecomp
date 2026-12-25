# unit.py : writes u/unit.cpp (all functions of the Kraken file) from F.pkl, FUN.tsv (address, symbol regex)
import pickle,re,os
K='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_KRAKEN_1/'; A='CCreatureAction_Kraken'
F=pickle.load(open(K+'F.pkl','rb')); os.makedirs(K+'u',exist_ok=True)
MV=[('RiseUp','00925390','IsUsingAnimationMovement','false'),('RiseUp','009253a0','IsToFaceTargetAtStart','true'),('ReturnToWater','00925420','IsUsingAnimationMovement','false'),('LowPoseInto','009254a0','IsUsingAnimationMovement','false'),('LowChargeLoop','00925540','IsUsingAnimationMovement','false'),('LowAttackInto','009255c0','IsUsingAnimationMovement','false'),('LowAttackLoop','00925660','IsUsingAnimationMovement','false'),('LowAttackOutOf','009256e0','IsUsingAnimationMovement','false'),('HighAttackInto','00925760','IsUsingAnimationMovement','false'),('HighAttackLoop','00925800','IsUsingAnimationMovement','false'),('HighAttackOutOf','00925880','IsUsingAnimationMovement','false'),('RoarInto','00925900','IsUsingAnimationMovement','false'),('RoarLoop','00925990','IsUsingAnimationMovement','false'),('RoarOutOf','00925a10','IsUsingAnimationMovement','false')]
for n,a,m,v in MV: F.append((a,'bool %s%s::%s() const    // 0x%s\n{\n    return %s;\n}\n'%(A,n,m,a.upper(),v)))
SD=dict(RiseUp='00925a70',ReturnToWater='00925a90',LowPoseInto='00925ab0',LowChargeLoop='00925ad0',LowAttackInto='00925af0',LowAttackLoop='00925b10',LowAttackOutOf='00925b30',HighAttackInto='00925b50',HighAttackLoop='00925b70',HighAttackOutOf='00925b90',RoarInto='00925bb0',RoarLoop='00925bd0',RoarOutOf='00925bf0')
F.sort(); D='''CCOMBATACTIONBASE_ALLOWSCOMBINATIONANIMS BASE_OBJECT CCHARSTRING CCLASS DEF_CLASS_BASE CTCBASE CTHING CTHING_STATTYPEFLAGS CTHING_GETTC_ORIGINAL_CHAIN CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CTHINGAICREATURE CTHINGAICREATURE_IMMUNETOATTACK
CINTELLIGENTPOINTER CINTELLIGENTPOINTER_DEREFERENCE CINTELLIGENTPOINTER_COMPARE_NULL_INT IS_THING_ALIVE CCOUNTEDPOINTER C3DVECTOR CCREATUREACTIONBASE CCREATUREACTIONBASE_FULL_MEMBERS CCREATUREACTIONBASE_ACCESSORS
CCOMBATACTIONBASE_MELEE CCOMBATACTIONBASE_MELEE_COPYCTOR CCOMBATACTIONBASE_FRAMEUPDATE CCOMBATACTIONBASE_INITIALISE CCOMBATACTIONBASE_FINISHACTION CCOMBATACTIONBASE_ONANIMATIONLOADED CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS CCOMBATACTIONBASE_SOUNDCTOR CCOMBATACTIONBASE_TARGETCTOR CCOMBATACTIONBASE_SETCOMBATANIMATION
CTCKRAKEN_SETHEADTRACKING_INLINE CTCKRAKEN_PHASE_ACCESSORS_INLINE CTCTARGETED CTCBOSS_EFFECTS CWORLD NCREATUREMODE_QUERIES CTCCREATUREMODEMANAGER KRAKEN_ROAR KRAKEN_ATTACK_ACTIONS KRAKEN_IMPLICIT_COPY'''.split()
I='''rebuild_abi.h fable_string.h engine/C3DVector.h engine/CIntelligentPointer.h engine/CCountedPointer.h stlport/fable_containers.h engine/CThingAICreature.h engine/CThingCreatureBase.h engine/CTCKraken.h engine/CTCBoss.h engine/CTCTargeted.h engine/CTCCreatureModeManager.h engine/CDefPointer.h engine/CCreatureActionBase.h engine/CSoundPair.h engine/CCombatActionBase.h engine/ThingAlive.h engine/CCreatureAction_KrakenRoar.h'''.split()
t=''.join('#define FABLE_RETAIL_%s\n'%x for x in D)+''.join('#include "%s"\n'%x for x in I)+'namespace {\n'+'\n'.join(b for a,b in F)+'}\n'
open(K+'u/unit.cpp','w').write(t)
fn=[]
for a,b in F:
    m=re.search(r'(%s\w+)::(\w+)\('%A,b); c,f=m[1],m[2]; fn.append((a,r'\?\?0%s@'%c if c==f else r'\?%s@%s@'%(f,c)))
for n,a in SD.items(): fn.append((a,r'\?\?_[GE]%s%s@'%(A,n)))
open(K+'FUN.tsv','w').write(''.join('%s\t%s\n'%x for x in sorted(fn))); print(len(fn))
