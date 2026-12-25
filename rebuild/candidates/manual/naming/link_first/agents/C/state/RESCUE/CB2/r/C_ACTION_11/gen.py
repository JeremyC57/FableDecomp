import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r'); from act import *
K=Kit('C_ACTION_11','CCHARSTRING BASE_OBJECT DEF_CLASS_BASE CTHING CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CINTELLIGENTPOINTER CCOUNTEDPOINTER C3DVECTOR CCREATUREACTIONBASE CCREATUREACTIONBASE_FULL_MEMBERS KRAKEN_ROAR','fable_string.h stlport/fable_containers.h engine/CThingCreatureBase.h engine/CCreatureActionBase.h engine/CCombatActionBase.h')
B='CCombatActionBase'; AR='AAVCThingCreatureBase@@'; C1='CThingCreatureBase& creature'
def ctor(n,a,prio,args=C1,mem=''):   # declaration, with the body behind <CLASS>_INLINE_CTOR
    c=X+n; U=c.upper()
    return ['#ifdef %s%s_INLINE_CTOR'%(R,U),'%s(%s) : CCombatActionBase(creature, %d, CSoundPair())%s { }'%(c,args,prio,mem),'#else','%s(%s);   // 0x%s'%(c,args,a.upper()),'#endif']
def lines(l): return ''.join(x+'\n' if x.startswith('#') else '    '+x+'\n' for x in l)
V=lambda *l: ''.join('    virtual %s;%s\n'%(s,' '*max(1,60-len(s))+'// slot %s 0x%s'%(n,a)) for s,n,a in l)
AM='bool IsUsingAnimationMovement() const'; PH='bool IsMovementUsingPhysics() const'; CL='CCreatureActionBase* Clone() const'; IN='void Initialise()'; FI='void FinishAction()'; FU='void FrameUpdate()'; EV='bool IsToEvadeAllHits() const'
K.new(X+'TentacleIdle',B,B,'public:\n'+lines(ctor('TentacleIdle','008cf920',50))+V((IN,12,'008CF2A0'),(CL,11,'008CFB40'),(AM,57,'008CF960'),(PH,59,'008CF970')),'0x114','01284dac',81,'No member of its own.')
K.new(X+'TentacleStrikeLoop',B,B,'public:\n'+lines(ctor('TentacleStrikeLoop','008cf990',150,C1+', long start_tick = -1',', StartTick(start_tick), Interrupt(false), StartHealth(0.0f)'))+V((CL,11,'008CFB70'),(IN,12,'008CF370'),(FU,56,'008CF460'),(FI,4,'008CF7D0'),(AM,57,'008CF9E0'),(PH,59,'008CF9F0'))+'private:\n    long StartTick;                                             // +0x114\n    bool Interrupt;                                             // +0x118\n    float StartHealth;                                          // +0x11c\n','0x120','01284ef4',81,'Members: Ego_r.pdb.')
K.new(X+'TentacleStrikeOutOf',B,B,'public:\n'+lines(ctor('TentacleStrikeOutOf','008cfa10',250))+V((CL,11,'008CFBD0'),(IN,12,'008CF540'),(EV,45,'008CFA50'),(AM,57,'008CFA60'),(PH,59,'008CFA70'),('bool IsOverrideableByActionOfSamePriority() const',24,'008CFA80')),'0x114','0128503c',81,'No member of its own.')
K.new(X+'SummonerSummonOutOf',B,B,'public:\n'+lines(['%sSummonerSummonOutOf(%s);   // 0x008CBD50'%(X,C1)])+V((CL,11,'008CC570'),(IN,12,'008CB120')),'0x114','01282f8c',81,'No member of its own.')
def vm(n,dec): 
    c=X+n; h=K.have(c); k=[m for m in re.finditer(r'^class %s ?: ?public \w+ ?\{.*\n'%c,h,re.M)]; pos=h.index('#ifdef %s%s_VIRTUAL_MODEL'%(R,c.upper())); K.edit(c,dec,[i for i,m in enumerate(k) if m.start()>pos][0])
    K.write(c,re.sub(r'^    (#\w+.*)$',r'\1',K.have(c),flags=re.M))
vm('TentacleRise',ctor('TentacleRise','00925250',250)); vm('TentacleStrikeInto',ctor('TentacleStrikeInto','009252c0',150)); vm('SummonerDead',ctor('SummonerDead','008e4b80',250))
vm('TentacleStrikeGetHit',['CCreatureAction_TentacleStrikeGetHit();   // 0x008CF8F0']); vm('SummonerUnsheatheStrike',['CCreatureAction_SummonerUnsheatheStrike();   // 0x008CBEE0'])
def mk(n,a,sw='{U}_VIRTUAL_MODEL {U}_CONSTRUCTORS',args=C1,base='CCombatActionBase(creature, %d, CSoundPair())',prio=0,mem='',body='{\n}\n',s=AR+'@Z',inc=()): K.put(a,X+n,sw,'@::@(%s)\n    : %s\n%s%s'%(args,base%prio if '%' in base else base,mem,body),inc,'??0%s@@QAE@%s'%(X+n,s))
mk('TentacleIdle','008cf920','',prio=50); mk('TentacleStrikeOutOf','008cfa10','',prio=250); mk('SummonerSummonOutOf','008cbd50','',prio=50)
mk('TentacleStrikeLoop','008cf990','',C1+', long start_tick',prio=150,mem='    , StartTick(start_tick)\n    , Interrupt(false)\n    , StartHealth(0.0f)\n',s=AR+'J@Z')
mk('TentacleRise','00925250',prio=250); mk('TentacleStrikeInto','009252c0',prio=150); mk('SummonerDead','008e4b80',prio=250)
mk('TentacleStrikeGetHit','008cf8f0',args='',base='CCombatActionBase(150)',s='XZ'); 
K.PRE,K.INC=K.PRE,K.INC
# ---- unsheathe / sheathe
mk('SummonerUnsheatheStrike','008cbee0','CCREATUREACTION_UNSHEATHEWEAPONS CCREATUREACTION_UNSHEATHEWEAPONS_CONSTRUCTORS VT_CCREATUREACTION_UNSHEATHEWEAPONS {U}_VIRTUAL_MODEL {U}_CONSTRUCTORS',args='',base='CCreatureAction_UnsheatheWeapons()',s='XZ',inc=['EUnsheatheWeaponType'])
c=X+'SheatheWeapons'; h=K.have(c); U=c.upper()
o='    CCreatureAction_SheatheWeapons(CThingCreatureBase& creature);        // 0x008CC370\n'; assert h.count(o)==1
h=h.replace(o,'#ifdef %s%s_INLINE_CTOR\n    // Opt-in %s, off by default: the constructor where Fable.exe expands it (0x008CBF00).\n    CCreatureAction_SheatheWeapons(CThingCreatureBase& creature) : CCombatActionBase(creature, 0, CSoundPair()), PlayedSound(false) { }\n#else\n%s#endif\n'%(R,U,D,o))
o='#ifdef FABLE_RETAIL_CAISTATEGROUP_GOSSIP\n'; assert h.count(o)==1; h=h.replace(o,'#if defined(FABLE_RETAIL_CAISTATEGROUP_GOSSIP) || defined(%sVT_%s)   // VT_ %s: the whole class table\n'%(R,U,D)); K.write(c,h); K.done[c]=1
mk('SummonerSheatheWeapon','008cbf00','VT_CCREATUREACTION_SHEATHEWEAPONS CCREATUREACTION_SHEATHEWEAPONS_INLINE_CTOR',base='CCreatureAction_SheatheWeapons(creature)')
c=X+'SummonerLightningOrbInto'; h=K.have(c); U=c.upper()
o='#ifdef %s%s_FINISHACTION\n'%(R,U); assert h.count(o)==1
h=h.replace(o,'#ifdef %sVT_%s\n    // Opt-in %s, off by default: the virtual functions of the PDB class records; the class table then has retail\'s whole list. Declarations only.\n'%(R,U,D)+V((CL,11,'008CC5A0'),('void PerformAction()',3,'008CB1A0'),(FU,56,'008CAD50'),(FI,4,'008CABE0'))+'#endif\n'+o); K.write(c,h); K.done[c]=1
mk('SummonerLightningOrbInto','008cbd90','{U}_CLASS VT_{U}',args=C1+', CThing& target',base='CCombatActionBase(creature, target, 150, CSoundPair())',body='{\n    {\n        CCharString name("LIGHTNING_ORB_INTO", -1);   // scoped named local (a bare temporary would reuse eax, GOTCHAS)\n        SetCombatAnimation(name);\n    }\n}\n',s=AR+'AAVCThing@@@Z')
# ---- callers
import shutil
def hand(a,cls,extra=(),inc=()):
    t=open(K.A+'hand/%s.cpp'%a).read(); hd=K.head(a,None,'// Class %s: the shared headers in place of the local copies of the action classes; the class table has retail\'s whole list.'%D)
    U=[(X+c).upper() for c in cls]; d=K.PRE+list(extra)+[u+'_INLINE_CTOR' for u in U]+[u+x for c,u in zip(cls,U) if c in ('TentacleRise','TentacleStrikeInto','SummonerDead') for x in ('_VIRTUAL_MODEL','_CONSTRUCTORS')]
    d=[x for x in d if x!='CCREATUREACTION_TENTACLESTRIKELOOP_INLINE_CTOR' or a!='008cf7d0']
    I=list(inc)+K.INC+['engine/%s%s.h'%(X,c) for c in cls]
    open(K.A+'e/%s.cpp'%a,'w').write('\n'.join(hd)+'\n'+''.join('#define %s%s\n'%(R,x) for x in dict.fromkeys(d))+''.join('#include "%s"\n'%x for x in dict.fromkeys(I))+t); K.rows.append(a)
AI=['CAISTATEGROUPBASE','CAISTATEGROUPBASE_MEMBERS','CAISTATEGROUPBASE_PERFORMACTION']
AH=['engine/fable_ai_action_enums.h','engine/CAIStateGroupBase.h']
hand('009250f0',['TentacleIdle'],AI[:2]+['CAISTATEGROUPBASE_PERFORMACTIONONCE'],AH); hand('00925170',['TentacleRise'],AI,AH); hand('009251e0',['TentacleStrikeInto'],AI,AH)
hand('008dfef0',['SummonerDead'])
GT=['CTHING_GETTC_EXPANDED']
hand('008cf610',['TentacleIdle','TentacleRise'],GT+['CTCTARGETED','CTCCREATUREMODEMANAGER'],['engine/CThing.h','engine/CVectorMap.h','engine/CTCTargeted.h','engine/CTCCreatureModeManager.h'])
hand('008cf700',['TentacleStrikeLoop','TentacleStrikeInto'],GT+['CTCCREATUREMODEMANAGER'],['engine/CThing.h','engine/CVectorMap.h','engine/CTCCreatureModeManager.h'])
hand('008cf7d0',['TentacleStrikeOutOf','TentacleStrikeLoop'],GT+['CTCKRAKENTENTACLE_TRACK_PASS26','CWORLD','CMAINGAMECOMPONENT'],['fable_string.h','stlport/fable_containers.h','engine/C3DVector.h','engine/CThing.h','engine/CVectorMap.h','engine/CTCKrakenTentacle.h','engine/CWorld.h','engine/CMainGameComponent.h'])
# ---- sit down (0x012781FC)
c=X+'SitDown'; U=c.upper(); K.PRE=[x for x in K.PRE if x!='KRAKEN_ROAR']+['CCOUNTEDPOINTER']; K.INC=[x for x in K.INC if 'CCombat' not in x]
h=K.have(c); o='    virtual ~CCreatureAction_SitDown();                                  // 0x008ABAA0\n'; assert h.count(o)==1
h=h.replace(o,'#ifndef FABLE_RETAIL_CCREATUREACTION_SITDOWN_IMPLICIT_DTOR   // opt-in (row 0x008ABAA0, which emits it): the implicit destructor; retail has no table store in it\n'+o+'#endif\n')
o='protected:\n    virtual CCreatureActionBase* Clone() const;                          // slot 11 0x008AE2A0\n'; assert h.count(o)==1
h=h.replace(o,'#ifndef %sVT_%s   // opt-in %s: Clone is public in Ego_r.pdb and FableWin.pdb (UBE)\nprotected:\n#endif\n'%(R,U,D)+o[len('protected:\n'):]); K.write(c,h); K.done[c]=1
SW='{U} {U}_RTTI_DECLS {U}_IMPLICIT_DTOR VT_{U}'
K.put('008ab9d0',c,SW+' CCREATUREACTIONBASE_ANIMCTOR',"@::@(CThingCreatureBase& creature, const CAnimationEntry& animation, CCountedPointer<NCreatureMode::CModeSitBase> sitMode)\n    : CCreatureActionBase(creature, -1.0f, 0.0f, animation, CSoundPair(), 0, 1)\n    , PSitMode(sitMode)\n{\n}\n"+DT,leaf='??0%s@@QAE@AAVCThingCreatureBase@@ABVCAnimationEntry@@V?$CCountedPointer@VCModeSitBase@NCreatureMode@@@@@Z'%c)
K.put('008ae2a0',c,SW+' CCREATUREACTIONBASE_COPYCTOR CCOUNTEDPOINTER_COPY_DECL_ONLY','CCreatureActionBase* @::Clone() const\n{\n    return new @(*this);\n}\n'+DT)
# ---- constructors written in the class: thin rows of the file that expands them
for a,of,s in (('008cf920','008cf610','TentacleIdle@@QAE@'+AR+'@Z'),('008cf990','008cf700','TentacleStrikeLoop@@QAE@'+AR+'J@Z'),('008cfa10','008cf7d0','TentacleStrikeOutOf@@QAE@'+AR+'@Z'),('00925250','00925170','TentacleRise@@QAE@'+AR+'@Z'),('009252c0','009251e0','TentacleStrikeInto@@QAE@'+AR+'@Z'),('008e4b80','008dfef0','SummonerDead@@QAE@'+AR+'@Z'),('008cc370','008cbf00','SheatheWeapons@@QAE@'+AR+'@Z')):
    if a in K.rows: K.rows.remove(a)
    K.thin(a,of,'??0'+X+s)
for a,of,n in (('008cfae0','008cf700','TentacleStrikeLoop'),('008cc4c0','008cbee0','SummonerUnsheatheStrike'),('008cc4e0','008cbf00','SummonerSheatheWeapon'),('008ac330','008ab9d0','SitDown')): K.thin(a,of,'??_G%s@@UAEPAXI@Z'%(X+n))
K.thin('008abaa0','008ab9d0','??1%s@@UAE@XZ'%c)
NOTE={'g':'// Unit %s: the file of 0x%s, whose object emits the class table and with it this function (no code of its own).','c':'// Unit %s: the file of 0x%s, which expands this constructor; it is written in the class, so its object holds this copy too (no code of its own).','d':'// Unit %s: the file of 0x%s, whose object emits the implicit destructor (no code of its own).'}
def first(a,t,k='g'):
    f=K.A+'e/%s.cpp'%a; x=open(f).read(); l=x.split('\n')
    if t: 
        if l[0].startswith('// Leaf:'): l.insert(0,t)
        else: l[0]=t
    u=[i for i,y in enumerate(l) if y.startswith('// Unit (account C')]; assert len(u)==1; of=re.search(r'file of 0x(\w+)',l[u[0]])[1]; l[u[0]]=NOTE[k]%(D,of)
    open(f,'w').write('\n'.join(l))
for a in '008cf920 008cf990 008cfa10 00925250 009252c0 008e4b80 008cc370'.split(): first(a,None,'c')
first('008abaa0',"// CCreatureAction_SitDown::~CCreatureAction_SitDown() -- the implicit destructor: PSitMode at +0xa8 is released inline (count block destroy and delete at zero, fields cleared), then ~CCreatureActionBase 0x00693EF0 by tail call",'d')
first('008ac330',"// CCreatureAction_SitDown::`scalar deleting destructor'(unsigned int) -- slot 0 of the class table 0x012781FC: the implicit destructor expanded, then operator delete when bit 0 of the flags is set")
for a,n,t in (('008cfae0','TentacleStrikeLoop','01284EF4'),('008cc4c0','SummonerUnsheatheStrike','012834C4'),('008cc4e0','SummonerSheatheWeapon','0128360C')): first(a,"// CCreatureAction_%s::`scalar deleting destructor'(unsigned int) -- slot 0 of the class table 0x%s: ~CCombatActionBase 0x0062E900, then operator delete when bit 0 of the flags is set"%(n,t))
def sub(a,*prs):
    f=K.A+'e/%s.cpp'%a; x=open(f).read()
    for o,n in prs: assert x.count(o)==1,(a,o,x.count(o)); x=x.replace(o,n)
    open(f,'w').write(x)
sub('008ac330',("// `??_G` of a NON-polymorphic pair {CPhysicsMeshInfo, CCountedPointer} emitted by a delete-expression: the\n// implicit destructor is inlined -- the counted pointer (declared second, destroyed first)\n// releases its block (destroy function @ slot +4, flag-tested operator delete @ 0x00BFE9BC)\n// and nulls its fields, then the CPhysicsMeshInfo member's destructor @ 0x00693EF0 runs; bit 0 of the\n// flag argument selects the delete of the object itself. The manifest label is propagated.\n","// Shape: the implicit destructor is expanded: PSitMode releases its block (destroy function at +4, operator delete @ 0x00BFE9BC) and clears\n// its fields, then ~CCreatureActionBase @ 0x00693EF0 runs; bit 0 of the flags selects the delete of the object.\n"),('call CPhysicsMeshInfo::~CPhysicsMeshInfo','call CCreatureActionBase::~CCreatureActionBase'))
sub('008abaa0',("// Implicit/empty destructor: the CCountedPointer member at +0xa8 is released inline (decrement\n// the block's count, at zero call its destroy function with the object in ecx and delete the\n// block through the flag-tested operator delete @ 0x00BFE9BC, then null both fields), and\n// the base class destructor @ 0x00693EF0 runs by tail call. The manifest label is propagated.\n","// Name: Ego_r.pdb and FableWin.pdb type records mark the destructor compiler-generated; Fable.exe stores no class table in it.\n"))
sub('008cbf00',("an inlined __declspec(novtable) sheathe-weapon base (CCombatActionBase(owner, 0, zeroed CSoundPair) and its flag at +0x114 cleared)","the inlined constructor of CCreatureAction_SheatheWeapons (CCombatActionBase(creature, 0, zeroed CSoundPair), PlayedSound at +0x114 cleared; its own table store is dropped)"),
 ("so it belongs to an intermediate base whose inline constructor is\n// inlined here and which stores no vtable of its own (`__declspec(novtable)`);","so it belongs to the base CCreatureAction_SheatheWeapons, whose constructor is\n// expanded here and whose own table store the compiler drops;"))
sub('008ab9d0',("(CThingCreatureBase*, CAnimationEntry*, CCountedPointer<CModeSitBase>)","(CThingCreatureBase&, const CAnimationEntry&, CCountedPointer<CModeSitBase>)"),("(CThingCreatureBase*, float, float, CAnimationEntry*, const","(CThingCreatureBase&, float, float, const CAnimationEntry&, const"),("// Layout: PMode (CCountedPointer<CModeSitBase>) at +0xa8/+0xac; the PDB header (CCreatureAction_SitDown.h) sits 0x0c high, modelled locally.\n","// Layout: PSitMode (CCountedPointer<NCreatureMode::CModeSitBase>) at +0xa8/+0xac (Ego_r.pdb member, 0x0c higher there).\n"))
sub('008ae2a0',(" Local model: the generated engine headers for these\n//   classes carry the Ego_r (Dinkumware) layout and a data-member vptr, which cannot give the retail offsets or a vtable store.",""))
K.end(); os.system("python3 /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tools/pin.py %sinc/engine/*.h | tail -1"%K.A)
