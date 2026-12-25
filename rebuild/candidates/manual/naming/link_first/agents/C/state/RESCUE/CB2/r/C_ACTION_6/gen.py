import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r'); from act import *
K=Kit('C_ACTION_6','CCHARSTRING BASE_OBJECT DEF_CLASS_BASE CTHING CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CINTELLIGENTPOINTER CCOUNTEDPOINTER C3DVECTOR CCREATUREACTIONBASE CCREATUREACTIONBASE_FULL_MEMBERS KRAKEN_ROAR','fable_string.h stlport/fable_containers.h engine/CThingCreatureBase.h engine/CCreatureActionBase.h engine/CCombatActionBase.h')
B='CCombatActionBase'; O='CThingCreatureBase& creature'; T2='CThingCreatureBase& creature, CThing& target'; C=' {U}_CONSTRUCTORS'
def ctor(n,sig,addr): return '%s(%s);   // 0x%s'%(n,sig,addr.upper())
def cc(n,addr): return ctor(n,'const %s& other'%n,addr)
def cb(a,n,sw,sig,args,anim=None,mem='',inc=(),leaf=None,pfx=X):
    b='{\n    {\n        CCharString name("%s", -1);\n        SetCombatAnimation(name);\n    }\n}\n'%anim if anim else '{\n}\n'
    c=pfx+n; K.put(a,c,sw,'@::@(%s)\n    : CCombatActionBase(%s)\n%s%s'%(sig,args,mem,b),inc,leaf)
def leaf1(c,s='AAVCThingCreatureBase@@'): return '??0%s@@QAE@%s@Z'%(c,s)
CL='    virtual CCreatureActionBase* Clone() const;    // slot 11\n'; PA='    virtual void PerformAction();    // slot 3\n'; IN='    virtual void Initialise();    // slot 12\n'; FI='    virtual void FinishAction();    // slot 4\n'
SPELL=(('008bb2c0','BuildWillForceSpell',140,'WILL_CAST_FORCE_SPELL_BUILDUP'),('008bb5b0','BuildUpWillEnflameSpell',140,'ST_BUILD_UP_ENFLAME'),('008bb7d0','BuildUpPhysicalShieldSpell',140,'ST_BUILD_UP_PHYSICAL_SHIELD'),('008bba50','BuildWillTurncoatSpell',140,'ST_BUILD_UP_TURNCOAT'),('008bbc00','BuildDrainLifeSpell',140,'ST_BUILD_UP_DRAIN_LIFE'),('008bc000','BuildGhostSwordSpell',140,'ST_BUILD_UP_SUMMON_GHOST_SWORD'),('008bc6d0','BuildUpWillSummonSpell',140,'ST_BUILD_UP_SUMMON_SPELL'),('008bcdb0','BuildFireballSpell',140,'ST_BUILD_UP_FIREBALL_SPELL'),('008cdf90','BuildUpTimeSpell',145,'ST_BUILD_UP_SLOW_TIME'),('008ce630','BattleChargeTurnLeft',150,'ST_BATTLE_CHARGE_TURN_LEFT'),('008ce690','BattleChargeTurnRight',150,'ST_BATTLE_CHARGE_TURN_RIGHT'))
for a,n,p,s in SPELL:
    K.edit(X+n,[ctor(X+n,O,a)]); cb(a,n,'{U}_VIRTUAL_MODEL'+C,O,'creature, %d, CSoundPair()'%p,s,leaf=leaf1(X+n))
K.edit(X+'BuildUpBattleCharge',[ctor(X+'BuildUpBattleCharge','CThingCreatureBase& creature, class CThing& target','008ce3f0')])
cb('008ce3f0','BuildUpBattleCharge','{U}_VIRTUAL_MODEL'+C,T2,'creature, target, 140, CSoundPair()','ST_BATTLE_CHARGE_BUILD_UP')
cb('00855c40','BlockCounter','{U}_VIRTUAL_MODEL COMBAT_SETSTRUCK_PASS29','CThingCreatureBase& creature, CThingCreatureBase& target','creature, target, 150, CSoundPair()','BLOCK_COUNTER_ATTACK')
H='CCreatureActionHeroRunningStop'; K.edit(H,[ctor(H,O,'0085bba0')]); cb('0085bba0','HeroRunningStop','{U}_VIRTUAL_MODEL'+C,O,'creature, 0, CSoundPair()',pfx='CCreatureAction')
W2='CCreatureAction_UnsheatheWeapons'
K.edit(W2,[ctor(W2,'','008b8560'),ctor(W2,'CThingCreatureBase& creature, EUnsheatheWeaponType weapon_type','008b85d0')],1)
US='CCREATUREACTION_UNSHEATHEWEAPONS VT_{U}'+C; UI=['EUnsheatheWeaponType']
cb('008b8560','UnsheatheWeapons',US,'','150',mem='    , WeaponType(UNSHEATHE_ALL_WEAPONS)\n',inc=UI,leaf='??0%s@@QAE@XZ'%W2)
cb('008b8590','UnsheatheWeapons',US,O,'creature, 0, CSoundPair()',mem='    , WeaponType(UNSHEATHE_ALL_WEAPONS)\n',inc=UI)
cb('008b85d0','UnsheatheWeapons',US,'CThingCreatureBase& creature, EUnsheatheWeaponType weapon_type','creature, 150, CSoundPair()',mem='    , WeaponType(weapon_type)\n',inc=UI)
F=X+'CastWillFireballSpell'; K.edit(F,[ctor(F,O,'008bcd10'),ctor(F,'CThingCreatureBase& creature, long level_to_cast, bool immediate_cast, const CCharString& animation','008bcd60')])
cb('008bcd10','CastWillFireballSpell','{U}_VIRTUAL_MODEL'+C,O,'creature, 150, CSoundPair()',mem='    , ImmediateCast(false)\n    , OneAnimCast(false)\n    , LevelToCast(-1)\n',leaf=leaf1(F))
cb('008bcd60','CastWillFireballSpell','{U}_VIRTUAL_MODEL'+C,'CThingCreatureBase& creature, long level_to_cast, bool immediate_cast, const CCharString& animation','creature, 150, CSoundPair()',mem='    , ImmediateCast(immediate_cast)\n    , LevelToCast(level_to_cast)\n',leaf='??0%s@@QAE@AAVCThingCreatureBase@@J_NABVCCharString@@@Z'%F)
for n,a,b in (('DivineWrath','008bd170','008bd220'),('UnholyPower','008bd2e0','008bd390')):
    U=n.upper(); K.put(a,X+'BuildUp%sSpell'%n,'CCREATUREACTION_'+U,'@::@(CThingCreatureBase& creature, CCharString animation)\n    : CCombatActionBase(creature, 150, CSoundPair())\n{\n    SetCombatAnimation(animation);\n}\n')
F=X+'ForcePushOutOf'; K.edit(F,[ctor(F,O,'008e4800')]); K.edit(F,['CCreatureAction_ForcePushOutOf(CThingCreatureBase& creature) : CCombatActionBase(creature, 150, CSoundPair()), OnlyHitEnemies(false) { }   // 0x008E4800','void SetOnlyHitEnemies() { OnlyHitEnemies = true; }'],sw=F.upper()+'_INLINE_CTOR')
cb('008e4800','ForcePushOutOf','{U}_VIRTUAL_MODEL'+C,O,'creature, 150, CSoundPair()',mem='    , OnlyHitEnemies(false)\n')
F=X+'BriarRoseInvulnerableTeleport'; K.edit(F,[ctor(F,'CThingCreatureBase& creature, CThingCreatureBase& enemy','008e8c50'),cc(F,'008e8de0')]); K.copy('008e8de0',F,'VT_{U}'+C,B,'PEnemy')
K.copy('00957400',X+'BriarRoseIntoInvulnerable','BRIAR_ROSE',B,'PEnemy')
F=X+'BriarRoseForcePush'; K.new(F,B,B,'public:\n    CCreatureAction_BriarRoseForcePush(CThingCreatureBase& creature, CThingCreatureBase& enemy);   // 0x009572A0\n    CCreatureAction_BriarRoseForcePush(const CCreatureAction_BriarRoseForcePush& other);   // 0x00957480\n'+PA+CL+IN+'private:\n    CIntelligentPointer<CThingCreatureBase> PEnemy;    // +0x114\n','0x11c','01294cd4','81','Members: Ego_r.pdb.',['CIntelligentPointer']); K.copy('00957480',F,'',B,'PEnemy')
cb('00957170','BriarRoseShotFarInto','{U}_CLASS {U}_CTOR VT_{U}','CThingCreatureBase& creature, CThingCreatureBase& enemy','creature, enemy, 250, GetSoundPair(creature, "SWORD_SWING")','STRIKE_SHOT_FAR_INTO')
cb('009619c0','BanditKingLunge','{U} {U}_RTTI_DECLS VT_{U}',T2,'creature, target, 150, CSoundPair()')
FR='    virtual void FrameUpdate();    // slot 13\n'; IM=''.join('    virtual bool %s() const;\n'%x for x in ('IsClearingMovementVector','IsPreventingNormalMovement')); BT=CL+'protected:\n'+FI
for a,n,p,s,t,v in (('0085bb60','CCreatureActionHeroJump',2,None,'012766a4',IM+CL+IN+FI+FR),('00982c10',X+'BeetleTakeOff',0,'TAKE_OFF','012995ec',BT),('00982c70',X+'BeetleLand',0,'LAND','01299734',BT)):
    K.new(n,B,B,'public:\n    %s(CThingCreatureBase& creature);   // 0x%s\n'%(n,a.upper())+v,'0x114',t,'81','No member of its own.')
    cb(a,n,'',O,'creature, %d, CSoundPair()'%p,s,pfx='',leaf=leaf1(n))
I=X+'UndeadIdleUnderground'
h=show('rebuild/include/engine/%s.h'%I); o='};\n#endif // FABLE_ENGINE_'; assert h.count(o)==1
K.write(I,h.replace(o,'''};
#ifdef FABLE_RETAIL_CCREATUREACTION_UNDEADIDLEUNDERGROUND_INLINE_CTOR
// Opt-in %s, off by default: the constructor's body, for 0x008EC700, where Fable.exe has it expanded in place.
inline CCreatureAction_UndeadIdleUnderground::CCreatureAction_UndeadIdleUnderground(CThingCreatureBase& creature) : CCombatActionBase(creature, 50, CSoundPair()) { }
#endif
#endif // FABLE_ENGINE_'''%D)); K.done[I]=1
cb('0074dd20','UndeadIdleUnderground','{U}_RTTI_DECLS {U}_RTTI_DECLS2 VT_{U}',O,'creature, 50, CSoundPair()')
R2=X+'UndeadReturnToEarth'
K.put('008ec700',R2,'{U}_VIRTUAL_MODEL CCREATUREACTION_UNDEADIDLEUNDERGROUND_INLINE_CTOR CCREATUREACTION_UNDEADIDLEUNDERGROUND_RTTI_DECLS CCREATUREACTION_UNDEADIDLEUNDERGROUND_RTTI_DECLS2 VT_CCREATUREACTION_UNDEADIDLEUNDERGROUND','''void @::FinishAction()
{
    CCombatActionBase::FinishAction();
    if (FramesRunning >= TotalTime)
        PCreature->SetCurrentAction(CCreatureAction_UndeadIdleUnderground(*PCreature));
}
''',['CCreatureAction_UndeadIdleUnderground'],'?FinishAction@%s@@UAEXXZ'%R2)
F=X+'DragonFireBlastForward'; h=show('rebuild/include/engine/%s.h'%F); o='    CCreatureAction_DragonFireBlastForward(CThingCreatureBase& creature,CThing& target) : CCreatureAction_DragonFireBlastBase(creature,target) {}\n'; assert h.count(o)==1
K.write(F,h.replace(o,'#ifdef FABLE_RETAIL_CCREATUREACTION_DRAGONFIREBLASTFORWARD_CONSTRUCTORS\n    // Opt-in %s, off by default: the constructor as in Ego_r.pdb and FableWin.pdb. Declaration only.\n    CCreatureAction_DragonFireBlastForward(CThingCreatureBase& creature, CThing& target);   // 0x00953750\n#else\n%s#endif\n'%(D,o))); K.done[F]=1
EH=' CENGINEPERSISTENTPRIMITIVEBASE CIVCOUNTEDPOINTER CENGINEPRIMITIVEHANDLE CENGINEPRIMITIVEHANDLE_DTOR'; DL='CCREATUREACTION_DRAGONFIREBLASTBASE JACKDRAGON_HOVER_PASS27 JACKDRAGON_NATIVE_ACTION_SLOTS_PASS27'+EH
K.put('00953750',F,DL+C,'@::@(CThingCreatureBase& creature, CThing& target)\n    : CCreatureAction_DragonFireBlastBase(creature, target)\n{\n}\n')
K.put('00953eb0',F,DL+C+' CINTELLIGENTPOINTER_COPY CCREATUREACTIONBASE_COPYCTOR CCREATUREACTION_DRAGONFIREBLASTBASE_CONSTRUCTORS','CCreatureActionBase* @::Clone() const\n{\n    return new @(*this);\n}\n',leaf='?Clone@%s@@UBEPAVCCreatureActionBase@@XZ'%F)
for n,a,s in (('DivineWrath','008bd220','DIVINE_WRATH'),('UnholyPower','008bd390','UNHOLY_POWER')):
    t=show(SRC[a]); s=re.search(r'CCharString\("(\w+)"',t)[1]
    K.put(a,X+'ReleaseAndLoop%sSpell'%n,'CSOUNDPAIR_ORIGINAL_CTORS CCREATUREACTION_%s BUILDUP_%s_CTOR_BODY_PASS31'%(n.upper(),n.upper()),'@::@(CThingCreatureBase& creature)\n    : CCreatureAction_BuildUp%sSpell(creature, CCharString("%s", -1))\n{\n}\n'%(n,s),[X+'BuildUp%sSpell'%n])
def patch(a,defs,inc=()):
    t=show(SRC[a]); hd=t.split('\n'); n=next(i for i,x in enumerate(hd) if not x.startswith('//')); i=next(i for i,x in enumerate(hd) if x.startswith('#'))
    hd[i:i]=['// Class tables %s: the switches give the classes their whole list of virtual functions.'%D]+['#define FABLE_RETAIL_'+x for x in defs]
    open(K.A+'e/%s.cpp'%a,'w').write('\n'.join(hd)); K.rows.append(a)
PI='CCombatAction_WillForcePushInto'; h=show('rebuild/include/engine/%s.h'%PI); o='#ifdef FABLE_RETAIL_CCOMBATACTION_WILLFORCEPUSHINTO_FINISHACTION\n'; assert h.count(o)==1
K.write(PI,h.replace(o,'''#ifdef FABLE_RETAIL_CCOMBATACTION_WILLFORCEPUSHINTO_CLONE_INITIALISE
    // Opt-in %s, off by default: the class's other two virtual functions, as in Ego_r.pdb and FableWin.pdb. Declarations only.
private:
    virtual CCreatureActionBase* Clone() const;                          // slot 11
public:
    virtual void Initialise();                                           // slot 12
#endif
'''%D+o)); K.done[PI]=1
OG=['VT_CCOMBATACTIONBASE','CCREATUREACTION_ONGENERATE_RTTI_DECLS','GENERATOR_CREATE_PASS29']
patch('008a9100',OG); patch('00974110',OG+['CCOMBATACTION_WILLFORCEPUSHINTO_FINISHACTION','CCOMBATACTION_WILLFORCEPUSHINTO_ISTOFACETARGET','CCOMBATACTION_WILLFORCEPUSHINTO_CLONE_INITIALISE'])
M='NCreatureMode_CModeChargeForcePush'
K.put('008dff50',M,'CTCCREATUREMODEMANAGER_NO_CONTAINERS CCHARSTRING_GETCRC_INLINE CANIMFILTEROFGROUP_INLINE_CTOR CANIMFILTERBASE_SIZE_PASS27 CCREATUREACTION_FORCEPUSHOUTOF_VIRTUAL_MODEL CCREATUREACTION_FORCEPUSHOUTOF_INLINE_CTOR','''void NCreatureMode::CModeChargeForcePush::FrameUpdate()
{
    CModeBase::FrameUpdate();
    CThingCreatureBase& creature = static_cast<CThingCreatureBase&>(ParentThing);
    if (creature.GetTypeFlags() & 8) {
        CCreatureAction_ForcePushOutOf action(creature);
        if (OnlyHitEnemies)
            action.SetOnlyHitEnemies();
        creature.SetCurrentAction(action);
    }
}
''',[X+'ForcePushOutOf'])
from virt import virt
def vt(n,names):
    c=X+n; h=K.have(c); k=[m for m in re.finditer(r'^class %s ?: ?public \w+ ?\{.*\n(public:\n)?'%c,h,re.M)]; m=k[1 if n=='UnsheatheWeapons' else 0]; U=c.upper(); V={re.search(r'(\w+)\(',v[1])[1]:v for v in virt(c)}
    K.write(c,h[:m.end()]+('' if m[1] else 'public:\n')+'#ifdef %sVT_%s\n    // Opt-in %s, off by default: virtual functions of the PDB class records; the class table then has retail\'s whole list. Declarations only.\n%s#endif\n'%(R,U,D,''.join('    virtual %s;%s\n'%(V[x][1],'' if V[x][3]!='F' else '   // FableWin.pdb only') for x in names.split()))+h[m.end():]); K.done[c]=1
vt('UnsheatheWeapons','PerformAction FinishAction Clone Initialise'); vt('BriarRoseInvulnerableTeleport','Clone'); vt('BriarRoseShotFarInto','Clone IsToFaceTarget'); vt('UndeadIdleUnderground','FinishAction Clone Initialise')
vt('BanditKingLunge','PerformAction FinishAction Clone Initialise IsToCauseRecoil OnAnimationLoaded')
J='CCreatureActionHeroJump'
K.put('0085baf0',J,'','void @::FinishAction()\n{\n    PCreature.GetPItem();\n    CCombatActionBase::FinishAction();\n}\n',leaf='?FinishAction@%s@@UAEXXZ'%J)
K.put('0085b8a0',J,'','bool @::IsPreventingNormalMovement() const\n{\n    return FramesRunning + 1 < TotalTime;\n}\n',leaf='?IsPreventingNormalMovement@%s@@UBE_NXZ'%J)
K.put('008ec210',I,'VT_{U}','void @::FinishAction()\n{\n    CCombatActionBase::FinishAction();\n}\n',leaf='?FinishAction@%s@@UAEXXZ'%I)
K.end(); import os; os.system("python3 /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tools/pin.py %sinc/engine/*.h | tail -1"%K.A)
