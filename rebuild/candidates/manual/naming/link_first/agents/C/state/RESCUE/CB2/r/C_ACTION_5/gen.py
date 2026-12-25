import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r'); from act import *
K=Kit('C_ACTION_5','CCHARSTRING BASE_OBJECT DEF_CLASS_BASE CTHING CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CINTELLIGENTPOINTER CCOUNTEDPOINTER C3DVECTOR CCREATUREACTIONBASE CCREATUREACTIONBASE_FULL_MEMBERS','fable_string.h stlport/fable_containers.h engine/CThingCreatureBase.h engine/CThing.h engine/CCreatureActionBase.h')
B='CCreatureActionBase'; O='CThingCreatureBase& creature'; AN='CCREATUREACTIONBASE_ANIMCTOR '; C=' {U}_CONSTRUCTORS'
def anim(a,n,sw,sig,t,b,name,tail='0, 0',mem='',inc=(),i0=None):
    K.put(a,X+n,AN+sw,'@::@(%s)\n    : CCreatureActionBase(creature, %s, %s, GetRandomAnimFromName(creature, "%s"), CSoundPair(), %s)\n%s{\n}\n'%(sig,t,b,name,tail,mem),inc,i0=i0)
AI='CThingAICreature& creature'; IA=['fable_string.h','stlport/fable_containers.h','engine/CThingAICreature.h','engine/CThing.h','engine/CCreatureActionBase.h']
def ctor(n,sig,addr): return '%s%s(%s);   // 0x%s'%(X,n,sig,addr.upper())
def cc(n,addr): return ctor(n,'const %s%s& other'%(X,n),addr)
for n,sig,a in (('YellOverHere','class CThingAICreature& creature','008421e0'),('StartFillingTankard',O,'00842a80'),('StopFillingTankard',O,'00842af0'),('CallSpouseHome',O,'00933cc0'),('DropWeapon',O,'007ecfd0'),('LookThroughWindow',O,'007eba20')): K.edit(X+n,[ctor(n,sig,a)])
K.edit(X+'HeroLoadRangedWeapon',[ctor('HeroLoadRangedWeapon','CThingCreatureBase& creature, class CThing& ranged_weapon','0078ae30')])
for n,a in (('DivineWrath','0069f090'),('UnholyPower','0069f0c0')): K.edit(X+'SheatheItemToInventory_For'+n,[ctor('SheatheItemToInventory_For'+n,'CThingCreatureBase& creature, const CCharString& animation, CCreatureActionBase* followUp, long priority',a)])
for n,a in (('Talk','0062f330'),('AimMissileWeapon','00719d50'),('ActivateQuest','0084c900'),('PickupGameObject','007eb260'),('UseLamp','0084c070'),('UseWallMount','0084c0f0'),('SpiritAttack','00855260')): K.edit(X+n,[cc(n,a)])
def impl(n,line,note):
    c=X+n; h=K.have(c); assert h.count(line)==1,(c,line)
    K.write(c,h.replace(line,'#ifndef %s%s_IMPLICIT_DTOR   // opt-in %s, off by default: the implicit destructor%s\n%s#endif\n'%(R,c.upper(),D,note,line))); K.done[c]=1
impl('DeclarePlayerACriminal',' virtual ~CCreatureAction_DeclarePlayerACriminal();\n',', expanded in the deleting destructor 0x00910C90')
impl('PerformExpressionExtended',' virtual ~CCreatureAction_PerformExpressionExtended();               // 0x0084ADC0\n',', expanded in the deleting destructor 0x0084B620')
c=X+'UnsheatheItemFromInventoryWithHasteAction'; h=K.have(c); l='virtual void FinishAction();\n'; assert h.count(l)==1
K.write(c,h.replace(l,l+'#ifdef %sVT_%s   // opt-in %s, off by default: slot 11, 0x006A0EF0 (private in the PDBs); the class table then has the own function\nprivate: virtual CCreatureActionBase* Clone() const;\n#endif\n'%(R,c.upper(),D))); K.done[c]=1
CL='    virtual CCreatureActionBase* Clone() const;    // slot 11\n'; PA='    virtual void PerformAction();    // slot 3\n'
K.new(X+'GiveMoneyToThing',B,B,'public:\n    CCreatureAction_GiveMoneyToThing(CThingCreatureBase& creature, CThing& receiving_thing, long amount);   // 0x007ED450\n    CCreatureAction_GiveMoneyToThing(const CCreatureAction_GiveMoneyToThing& other);   // 0x007ED700\n'+PA+CL+'private:\n    CIntelligentPointer<CThing> PReceivingThing;    // +0xA8\n    long Amount;                                    // +0xB0\n','0xb4','0127139c','70','Members: Ego_r.pdb.',['CIntelligentPointer'])
K.new(X+'SendMessage',B,B,'public:\n    CCreatureAction_SendMessage(CThingCreatureBase& creature, const CDefPointer<const CMessageEventDef>& def, CThingCreatureBase* target, const C3DVector& position, long extra_data);   // 0x00982210\n    CCreatureAction_SendMessage(const CCreatureAction_SendMessage& other);   // 0x00982750\n'+PA+CL+'private:\n    CDefPointer<const CMessageEventDef> PDef;    // +0xA8\n    C3DVector Pos;    // +0xAC\n    CIntelligentPointer<CThingCreatureBase> PTarget;    // +0xB8\n    long ExtraData;    // +0xC0\n','0xc4','0129947c','70','Members: Ego_r.pdb.',['CIntelligentPointer','CDefPointer','C3DVector'])
K.new(X+'SheatheTrophy',X+'SheatheItemToInventory',X+'SheatheItemToInventory','public:\n    CCreatureAction_SheatheTrophy(CThingCreatureBase& creature) : CCreatureAction_SheatheItemToInventory(creature, 0, 0x3ea) { }\n'+CL,'0xb0','0125fb14','70','No member of its own.')
for a,n,t,b,s,tl in (('0062d740','StartSneaking','0.0f','0.0f','ST_SNEAK','0, 1'),('0062d7f0','StopSneaking','0.0f','0.0f','ST_SNEAK','0, 2'),('007eba20','LookThroughWindow','-1.0f','0.5f','ST_HOMICIDAL_INTRO','0, 0'),('007ecfd0','DropWeapon','0.0f','0.0f','ST_IDLE','0, 0'),('00842a80','StartFillingTankard','-1.0f','0.0f','FILL_GLASS_INTO','0, 0'),('00842af0','StopFillingTankard','-1.0f','0.0f','FILL_GLASS_OUTOF','0, 0'),('00933cc0','CallSpouseHome','-1.0f','1.0f','STANDARD_CAST','0, 0')):
    anim(a,n,'{U}_VIRTUAL_MODEL '+('{U}_CTOR' if 'Sneak' in n else C),O,t,b,s,tl)
anim('008421e0','YellOverHere','CTHINGAICREATURE {U}_VIRTUAL_MODEL'+C,AI,'-1.0f','0.0f','ST_CALL_OVER',i0=IA)
TH='CThingCreatureBase& creature, CThing& receiving_thing, CThing& item'
anim('0062d9e0','GiveItemToThing','GIVE_ITEM_ACTION_PASS26 {U}_CTOR',TH,'-1.0f','0.75f','STANDARD_GIVE_OBJECT',mem='    , PReceivingThing(&receiving_thing)\n    , PItemBeingGiven(&item)\n')
anim('007ed780','ShowItemToThing','CREATURE_ACTION_COPY_LIFETIME {U}_CTOR',TH,'-1.0f','0.75f','STANDARD_SHOW_OBJECT',mem='    , PReceivingThing(&receiving_thing)\n    , PItemBeingShown(&item)\n')
anim('007ed450','GiveMoneyToThing','','CThingCreatureBase& creature, CThing& receiving_thing, long amount','-1.0f','0.75f','GIVE_MONEY',mem='    , PReceivingThing(&receiving_thing)\n    , Amount(amount)\n')
anim('0078ae30','HeroLoadRangedWeapon','{U}_CLASS CREATURE_ACTION_COPY_LIFETIME {U}_RTTI_DECLS'+C,'CThingCreatureBase& creature, CThing& ranged_weapon','-1.0f','1.0f','PROJECTILE_WEAPON_LOAD',mem='    , PRangedWeapon(&ranged_weapon)\n    , PAmmo(0)\n',inc=['CThingObject'])
anim('0062e020','Talk','','CThingCreatureBase& creature, CThing& talk_to_thing','-1.0f','0.0f','STANDARD_CAST',mem='    , PTalkToThing(&talk_to_thing)\n')
K.put('00843f50',X+'ActivateQuest','CCREATUREACTIONBASE_SOUNDCTOR {U}','@::@(CThingCreatureBase& creature, CThing* object, const CCharString& scriptName, bool loadResources)\n    : CCreatureActionBase(creature, CSoundPair(), 0, 0)\n    , ScriptName(scriptName)\n    , LoadResources(loadResources)\n    , PObjectToUse(object)\n{\n}\n')
K.copy('0062f330',X+'Talk',C,B,'PTalkToThing')
K.copy('00719d50',X+'AimMissileWeapon','{U}'+C,B,'PAmmo')
K.copy('007eb260',X+'PickupGameObject','{U} PICKUPGAMEOBJECT_ACTIONS_PASS33 {U}_RTTI_DECLS'+C,B,'PObject',['CIntelligentPointer'])
K.copy('0084c070',X+'UseLamp','{U} {U}_RTTI_DECLS'+C,B,'PObjectToUse')
K.copy('0084c0f0',X+'UseWallMount','{U}_CLASS {U}_IMPLICIT_DTOR'+C,B,'PObjectToUse')
K.copy('0084c900',X+'ActivateQuest','{U}'+C,B,'ScriptName LoadResources PObjectToUse')
K.copy('00855260',X+'SpiritAttack','{U}_TYPED {U}_CTOR {U}_PERFORMACTION'+C,B,'PTarget PParticleEmitter',tail=DT)
K.thin('00855100','00855260','??_GCCreatureAction_SpiritAttack@@UAEPAXI@Z')
K.copy('00911020',X+'DeclarePlayerACriminal','CTHINGPLAYERCREATURE {U}_IMPLICIT_DTOR',B,'PCriminal')
K.put('0084be30',X+'PerformExpressionExtended','{U}_IMPLICIT_DTOR EXPRESSION_FRAME BASE_OBJECT CCLASS DEF_CLASS_BASE CCHARSTRING CWIDESTRING CTHING CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CINTELLIGENTPOINTER CINTELLIGENTPOINTER_DEREFERENCE CTCBASE CCREATUREACTIONBASE CCREATUREACTIONBASE_FULL_MEMBERS CDEFSTRINGTABLE CINTELLIGENTPOINTER_COPY CCREATUREACTIONBASE_COPYCTOR','@::@(const @& other)\n    : CCreatureActionBase(other)\n'+''.join('    , %s(other.%s)\n'%(m,m) for m in 'PExpressionDef PPerformToThing ExpressionItemDefIndex EmoteIconAdded FrameCount ReplacedAction SoundEffectID'.split())+'{\n}\n'+DT,leaf='??0%s@@QAE@ABV0@@Z'%(X+'PerformExpressionExtended'),pre=[],i0=['fable_compiler.h','engine/CThingCreatureBase.h','engine/CCreatureAction_PerformExpressionExtended.h','engine/CExpressionDef.h'])
K.copy('008d6320',X+'FireMissileWeapon','{U}',B,'PTarget ShotAccuracyPercentage ShotDamageMultiplier ShotBuildupTime Decapitate DelayTimer PSpecialShotDef')
K.copy('00982750',X+'SendMessage','',B,'PDef Pos PTarget ExtraData',['CMessageEventDef'],DT)
K.copy('006a0c50',X+'SheatheItemToInventory','{U}_COPYCTOR_DECL {U}_IMPLICIT_DTOR',B,'PFollowUpAction',tail=DT)
K.copy('006a0e80',X+'UnsheatheItemFromInventory','CCREATUREACTION_UNSHEATHE_COPYCTOR',B,'PUnsheatheItem PFollowUpAction')
K.copy('006dfc50',X+'UnsheatheToShowToSheatheTrophy','CCREATUREACTION_UNSHEATHE_COPYCTOR {U}_IMPLICIT_DTOR',X+'UnsheatheItemFromInventory','ShowAnimName Trophy',tail=DT)
SG='CThingCreatureBase& creature, const CCharString& animation, CCreatureActionBase* followUp, long priority'
for a,n,s in (('0069f060','Enflame','_CLASS {U}_VIRTUALS {U}_RTTI_DECLS'),('0069f090','DivineWrath','_VIRTUAL_MODEL'),('0069f0c0','UnholyPower','_VIRTUAL_MODEL')): K.put(a,X+'SheatheItemToInventory_For'+n,'{U}'+s+C,'@::@(%s)\n    : CCreatureAction_SheatheItemToInventory(creature, animation, followUp, priority)\n{\n}\n'%SG,[X+'SheatheItemToInventory'])
K.put('0069f1f0',X+'UnsheatheItemFromInventoryWithHasteAction','CCREATUREACTION_UNSHEATHEHASTE CCREATUREACTION_UNSHEATHEHASTE_CTOR CCREATUREACTION_UNSHEATHEHASTE_PERFORMACTION VT_{U}','@::@(void* haste_key, CThingCreatureBase& creature, const CCharString& animation, CThing& item, long a, long b, CCreatureActionBase* follow_up)\n    : CCreatureAction_UnsheatheItemFromInventory(creature, animation, item, a, b, follow_up)\n    , HasteKey(haste_key)\n{\n}\n')
K.put('006df920',X+'SheatheTrophy','CCREATUREACTION_SHEATHEITEMTOINVENTORY_IMPLICIT_DTOR',DT.lstrip('\n'))
for a,n,sw,t,b,s,tl in (('00842150','DropGenericBox','CCREATUREACTION_GENERICBOX {U}_RTTI_DECLS','-1.0f','0.5f','ST_HOLD_BOX_PUT_DOWN','0, 0'),('00865a00','BeDazed','{U}_CLASS {U}_RTTI_DECLS','-1.0f','0.0f','DAZED_IDLE','0, 0'),('008c7f60','BanditKingChangeWeapons','','-1.0f','0.75f','BK_NEW_WEAPONS','0, 0'),('009110f0','OrderSecuritySweep','','-1.0f','0.0f','ALARM','0, 1'),('00911180','Curiosity','{U}','-1.0f','1.0f','WHATS_THAT','0, 0'),('00941b20','PlayHopscotch','{U} {U}_RTTI_DECLS','-1.0f','0.0f','PLAY_HOPSCOTCH','0, 0')): anim(a,n,sw,O,t,b,s,tl)
anim('00842270','ShowFear','CTHINGAICREATURE {U}_DERIVED',AI,'-1.0f','0.0f','STANDARD_SCARED','0, 1',i0=IA)
anim('00842300','AlertToPlayer','CTHINGAICREATURE',AI,'-1.0f','0.0f','WHATS_THAT','0, 0',i0=IA)
LT=X+'PlayAnimationWithLookTurning'; P='CCREATUREACTION_PLAYANIMATION CCREATUREACTION_PLAYANIMATION_IMPLICIT_DTOR'; F='useAnimationMovement, usePhysics'
K.put('00842db0',LT,P,'@::@(CThingCreatureBase& creature, const CCharString& animName, const CSoundPair& sound, bool useAnimationMovement, bool usePhysics, long c, long d)\n    : CCreatureAction_PlayAnimation(creature, animName, sound, useAnimationMovement, usePhysics, false, c, d)\n{\n}\n')
K.put('00842df0',LT,P,'@::@(CThingCreatureBase& creature, const CAnimationEntry& anim, bool stayOnLastFrame, bool looping, long numberOfTimesToLoop, const CSoundPair& sound,\n        bool useAnimationMovement, bool usePhysics, bool cameraUpdate, long c, long d)\n    : CCreatureAction_PlayAnimation(creature, anim, stayOnLastFrame, looping, numberOfTimesToLoop, sound, useAnimationMovement, usePhysics, cameraUpdate, c, d)\n{\n}\n')
K.put('00842e40',LT,P,'@::@(CThingCreatureBase& creature, const CAnimationEntry& anim, const CSoundPair& sound, bool useAnimationMovement, bool usePhysics, long c, long d)\n    : CCreatureAction_PlayAnimation(creature, anim, sound, useAnimationMovement, usePhysics, false, c, d)\n{\n}\n')
K.end(); import os; os.system("python3 /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tools/pin.py %sinc/engine/*.h | tail -1"%K.A)
