K='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_SUMMONER_1/'; A='CCreatureAction_Summoner'; import re
cr='CThingCreatureBase& creature'; tg=cr+', CThing& target'
F=[('00970240','%sLightningIdle::%sLightningIdle(%s)    // 0x00970240\n    : CCombatActionBase(creature, 50, CSoundPair())\n{\n}\n'%(A,A,cr)),
('009702d0','%sCharge::%sCharge(%s)    // 0x009702D0\n    : CCombatActionBase(creature, target, 150, CSoundPair())\n{\n}\n'%(A,A,tg)),
('00970370','%sChargeSuccess::%sChargeSuccess(%s)    // 0x00970370\n    : CCombatActionBase(creature, 150, CSoundPair())\n{\n}\n'%(A,A,cr)),
('00970420','%sChargeSuccess::%sChargeSuccess(%s)    // 0x00970420\n    : CCombatActionBase(creature, target, 150, CSoundPair())\n{\n}\n'%(A,A,tg))]
for n,a,s in (('LightningIdle','00970280','LIGHTNING_FOLLOWUP_IDLE'),('Charge','00970320','CHARGE'),('ChargeSuccess','009703d0','CHARGE_SUCCESS')):
    F.append((a,'void %s%s::Initialise()    // 0x%s\n{\n    {\n        CCharString name("%s", -1);\n        SetCombatAnimation(name);\n    }\n    CCombatActionBase::Initialise();\n}\n'%(A,n,a.upper(),s)))
for n,a,f,v in (('Charge','00970310','IsToFaceTargetAtStart','true'),('ChargeSuccess','009703b0','IsKnockdownStrike','true'),('ChargeSuccess','009703c0','IsBlockable','false'),('ChargeSuccess','00970410','IsToFaceTargetAtStart','true')):
    F.append((a,'bool %s%s::%s() const    // 0x%s\n{\n    return %s;\n}\n'%(A,n,f,a.upper(),v)))
for n,a in (('LightningIdle','009704d0'),('Charge','00970500'),('ChargeSuccess','00970530')):
    F.append((a,'CCreatureActionBase* %s%s::Clone() const    // 0x%s\n{\n    return new %s%s(*this);\n}\n'%(A,n,a.upper(),A,n)))
F.sort()
D='''CCOMBATACTIONBASE_ALLOWSCOMBINATIONANIMS BASE_OBJECT CCHARSTRING CCLASS DEF_CLASS_BASE CTCBASE CTHING CTHING_STATTYPEFLAGS CTHING_GETTC_ORIGINAL_CHAIN CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CTHINGAICREATURE
CINTELLIGENTPOINTER CINTELLIGENTPOINTER_DEREFERENCE CCOUNTEDPOINTER C3DVECTOR CCREATUREACTIONBASE CCREATUREACTIONBASE_FULL_MEMBERS
CCOMBATACTIONBASE_MELEE CCOMBATACTIONBASE_MELEE_COPYCTOR CCOMBATACTIONBASE_FRAMEUPDATE CCOMBATACTIONBASE_INITIALISE CCOMBATACTIONBASE_FINISHACTION CCOMBATACTIONBASE_ONANIMATIONLOADED CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS CCOMBATACTIONBASE_SOUNDCTOR CCOMBATACTIONBASE_TARGETCTOR CCOMBATACTIONBASE_SETCOMBATANIMATION
CSUMMONERDEF_VIRTUAL_MODEL CAISTATEGROUPBASE CAISTATEGROUPBASE_MEMBERS CAISTATEGROUPBASE_GETCREATURE CAISTATEGROUPBASE_PERFORMACTION CAISTATEGROUPBASE_COMBATPERFORMACTION CAISTATEGROUPBASE_AIACTIONS CAISTATEGROUPBASE_SPEECH CAIBRAIN_GETCREATURE
CAISTATEGROUP_SUMMONERCHARGE_VIRTUAL_MODEL CAISTATEGROUP_SUMMONERCHARGE_TYPED_MEMBERS CAISTATEGROUP_SUMMONERLIGHTNINGATTACK_VIRTUAL_MODEL CAISTATEGROUP_SUMMONERLIGHTNINGATTACK_TYPED_MEMBERS SUMMONERCHARGE_ACTIONS SUMMONERLIGHTNING_ACTIONS'''.split()
I='''rebuild_abi.h fable_string.h engine/C3DVector.h engine/CIntelligentPointer.h engine/CCountedPointer.h stlport/fable_containers.h engine/CThingAICreature.h engine/CThingCreatureBase.h engine/CDefPointer.h engine/CCreatureActionBase.h engine/CSoundPair.h engine/CCombatActionBase.h engine/CAIStateGroupBase.h engine/CAIBrain.h engine/CAIStateGroup_SummonerLightningAttack.h engine/CAIStateGroup_SummonerCharge.h'''.split()
open(K+'u/unit.cpp','w').write(''.join('#define FABLE_RETAIL_%s\n'%x for x in D)+''.join('#include "%s"\n'%x for x in I)+'namespace {\n'+'\n'.join(b for a,b in F)+'}\n')
fn=[]
for a,b in F:
    m=re.search(r'(%s\w+)::(\w+)\(([^)]*)\)'%A,b); c,f=m[1],m[2]; fn.append((a,(r'\?\?0%s@.*%s'%(c,'AAVCThing@@@Z' if 'target' in m[3] else 'Base@@@Z')) if c==f else r'\?%s@%s@'%(f,c)))
for n,a in (('LightningIdle','00970470'),('Charge','00970490'),('ChargeSuccess','009704b0')): fn.append((a,r'\?\?_[GE]%s%s@'%(A,n)))
open(K+'FUN.tsv','w').write(''.join('%s\t%s\n'%x for x in sorted(fn))); print(len(fn))
