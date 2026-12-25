import os,re,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; A=S+'lanes/CB2/r/C_ACTION_1/'; W=S+'wt_cb2_h'
def show(a):
    p=subprocess.check_output(['git','-C',W,'ls-files','rebuild/src/compiled/*/*_%s.cpp'%a],text=True).strip(); return subprocess.check_output(['git','-C',W,'show','HEAD:'+p]).decode('latin-1').replace('\r\n','\n')
def w(a,t): open(A+'e/%s.cpp'%a,'w',encoding='latin-1').write(t)
def rd(a): return open(A+'e/%s.cpp'%a,encoding='latin-1').read()
# 1. ~CCombatActionBase is out of line in Fable.exe (0x0062E900, a strong home): eight local base classes declare it, else the row writes a copy of its own
for a in '0074dac0 008bd0b0 008bd880 008f4cb0 008f4d00 008f4d60 00906ac0 00906b00'.split():
    t=rd(a); m=re.search(r'class CCombatActionBase : public CCreatureActionBase \{.*?    virtual void OnAnimationLoaded\(\);\n',t,re.S); assert m,a
    if '~CCombatActionBase();' not in t: t=t[:m.end()]+'public:\n    virtual ~CCombatActionBase();                       // 0x0062E900\n'+t[m.end():]
    w(a,t)
# 2. the homes that the tables name: their PDB names on the shared headers
def D(*x): return ''.join('#define FABLE_RETAIL_%s\n'%y for y in 'CCHARSTRING BASE_OBJECT DEF_CLASS_BASE CTHING CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CINTELLIGENTPOINTER CCOUNTEDPOINTER C3DVECTOR CCREATUREACTIONBASE CCREATUREACTIONBASE_FULL_MEMBERS KRAKEN_ROAR'.split()+list(x)+['VT_CCOMBATACTIONBASE'])
def I(*x): return '#include "fable_string.h"\n#include "stlport/fable_containers.h"\n'+''.join('#include "engine/%s.h"\n'%y for y in ('CThingCreatureBase','CCreatureActionBase','CCombatActionBase')+x)
X='CCreatureAction_'; GB='CCombatAction_GenericStrikeResponseBase'
N='// Name (account C, 2026-12-25): %s, as in Ego_r.pdb and FableWin.pdb; slot %s of table %s. %s\n'
def home(a,hd,defs,inc,body): w(a,''.join(l+'\n' for l in hd)+D(*defs)+I(*inc)+body)
def cm(a,keep=lambda l:True):
    o=[]
    for l in show(a).split('\n'):
        if not l.startswith('//'): break
        if not l.startswith('// Leaf:') and keep(l): o.append(l)
    return o
R=lambda a,n: '// Retail: Fable.exe @ 0x%s, %d bytes.'%(a.upper(),n)
T='// Class (account C, 2026-12-25): the shared headers in place of the %s; the name is the one of Ego_r.pdb and FableWin.pdb, slot %s of table %s.'
h=[l for l in cm('006f5720') if 'The class comes from the manifest' not in l]
h=[l.replace('SetHitter(CBaseObject*)','SetHitter(const CThing&)').replace('and destroyed @ 0x00A01C10. ','and destroyed @ 0x00A01C10.') for l in cm('006f5720')]
h=[l.replace('inlined default ctor over','inlined converting constructor over') for l in h]
h=[re.sub(r'(destroyed @ 0x00A01C10\.).*',r'\1',l) for l in h]
home('006f5720',h+[T%('local copies','40','0x01264734 and seven derived ones')],['VT_CCOMBATACTION_GENERICSTRIKERESPONSEBASE','CCOMBATACTION_GENERICSTRIKERESPONSEBASE_TYPED','CINTELLIGENTPOINTER_ASSIGN'],[GB],
 'void %s::SetHitter(const CThing& hitter)\n{\n    PThingThatHit = &hitter;\n}\n'%GB)
home('008f55f0',['// CCreatureAction_DragonFlight::IsToFaceTarget() const -- returns FaceTarget (+0x114)',R('008f55f0',7),T%('method class of its own','73','0x01288544')],['CCREATUREACTION_DRAGONFLIGHT_VIRTUAL_MODEL'],[X+'DragonFlight'],'bool %sDragonFlight::IsToFaceTarget() const\n{\n    return FaceTarget;\n}\n'%X)
home('008b6520',['// CCreatureAction_ProjectileCrouch::Initialise() -- the one of the base, a tail jump to 0x00857520',R('008b6520',5),T%('free function','12','0x0127AC94')],['CCREATUREACTION_PROJECTILECROUCH_CLASS','CCREATUREACTION_PROJECTILECROUCH_VIRTUALS'],[X+'ProjectileCrouch'],'void %sProjectileCrouch::Initialise()\n{\n    CCombatActionBase::Initialise();\n}\n'%X)
SD=['CCREATUREACTION_SCREAMERDRAINATTACK_PROTOTYPE','VT_CCREATUREACTION_SCREAMERDRAINATTACK']; SI=[X+'CastWillDrainLifeSpell',X+'ScreamerDrainAttack']
for a,f,s,v,n in (('006f5570','long %s::GetAnimationTransitionInTime() const','8','15',6),('006f5560','bool %s::IsToFaceTarget() const','73','true',3),('006f5550','bool %s::IsToFaceTargetAtStart() const','74','true',3)):
    f=f%(X+'ScreamerDrainAttack'); home(a,['// %s -- returns %s'%(f.split(' ',1)[1],v),R(a,n),T%('free function',s,'0x01261F7C')],SD,SI,f+'\n{\n    return %s;\n}\n'%v)
home('008bedc0',['// CCreatureAction_GenericAimProjectileWeapon::OnAnimationLoaded() -- the one of the base (0x00859EF0), then TotalTime (+0x10) is 7',R('008bedc0',17),T%('method class of its own','68','0x0127F614')],['CCREATUREACTION_GENERICAIMPROJECTILEWEAPON_PROTOTYPE','VT_CCREATUREACTION_GENERICAIMPROJECTILEWEAPON'],[X+'GenericAimProjectileWeapon'],'void %sGenericAimProjectileWeapon::OnAnimationLoaded()\n{\n    CCombatActionBase::OnAnimationLoaded();\n    TotalTime = 7;\n}\n'%X)
home('008c9dd0',['// CCreatureAction_NymphGetHit::OnAnimationLoaded() -- the one of the base (0x00859EF0), then ActionTime (+0x14) is half of TotalTime (+0x10)',R('008c9dd0',21),T%('method class of its own','68','0x01263F84')],['CCREATUREACTION_NYMPHGETHIT_PROTOTYPE','VT_CCREATUREACTION_NYMPHGETHIT','VT_'+GB.upper()],[X+'NymphGetHit'],'void %sNymphGetHit::OnAnimationLoaded()\n{\n    CCombatActionBase::OnAnimationLoaded();\n    ActionTime = TotalTime / 2;\n}\n'%X)
UD=['CCREATUREACTION_UNDEADRISEUP_CLASS','VT_CCREATUREACTION_RISEUP','VT_CCREATUREACTION_UNDEADRISEUP']; UI=[X+'RiseUp',X+'UndeadRiseUp']
home('0074dcb0',['// CCreatureAction_UndeadRiseUp::PerformAction() -- does nothing',R('0074dcb0',1),T%('free function','3','0x01268F44')],UD,UI,'void %sUndeadRiseUp::PerformAction()\n{\n}\n'%X)
home('0074dcc0',['// CCreatureAction_UndeadRiseUp::IsKnockdownStrike() const -- returns false',R('0074dcc0',3),T%('free function','19','0x01268F44')],UD,UI,'bool %sUndeadRiseUp::IsKnockdownStrike() const\n{\n    return false;\n}\n'%X)
for a,g,s in (('0074dcd0','IsBlockable','29'),('0074dcf0','WaitForMeshToLoad','69')):
    home(a,['// CCreatureAction_UndeadRiseUp::%s() const -- returns true'%g,R(a,3),T%('free function',s,'0x01268F44')],UD,UI,'bool %sUndeadRiseUp::%s() const\n{\n    return true;\n}\n'%(X,g))
# 3. the constructor of BriarRoseConcentrateOutof and the constructor of its base that it calls
HI=A+'inc/engine/'
def hs(h,a,b):
    t=open(HI+h).read()
    if b in t: return
    assert t.count(a)==1,(h,a); open(HI+h,'w').write(t.replace(a,b))
c=X+'CastWillDrainLifeSpell'; hs(c+'.h','    virtual void Initialise();','    %s(CThingCreatureBase& owner, CThingCreatureBase* target, long level, long drainDefIndex);    // 0x008BBBA0\n    virtual void Initialise();'%c)
c2=X+'BriarRoseConcentrateOutof'; hs(c2+'.h','    virtual CCreatureActionBase* Clone() const;','    %s(CThingCreatureBase& owner, CThingCreatureBase& target);    // 0x008C2CB0\n    virtual CCreatureActionBase* Clone() const;'%c2)
h=[l.replace('(CThingCreatureBase*, CThingCreatureBase*)','(CThingCreatureBase&, CThingCreatureBase&)').replace('(CThingCreatureBase*, CThingCreatureBase*, long, long)','(CThingCreatureBase&, CThingCreatureBase*, long, long)') for l in cm('008c2cb0')]
home('008c2cb0',h+['// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail\'s 81 slots.'],['CDEFSTRINGTABLE','CRESOURCELIST','CDEFINITIONMANAGER','CGAMEDEFINITIONMANAGER'],['CGameDefinitionManager',c2],
 '%s::%s(CThingCreatureBase& owner, CThingCreatureBase& target)\n    : %s(owner, &target, 0, CGameDefinitionManager::Get().GetDefGlobalIndexFromName("BRIAR_ROSE_DRAIN_LIFE_DEF"))\n{\n}\n'%(c2,c2,c))
h=[l.replace('CThingCreatureBase*, CThing*, long, long','CThingCreatureBase&, CThingCreatureBase*, long, long') for l in cm('008bbba0')]
home('008bbba0',h+['// Class (account C, 2026-12-25): the shared headers in place of the local copies; the name is the one of the three PDBs.'],['CINTELLIGENTPOINTER_ASSIGN'],[c],
 '%s::%s(CThingCreatureBase& owner, CThingCreatureBase* target, long level, long drainDefIndex)\n    : CCombatActionBase(owner, 150, CSoundPair())\n    , Level(level)\n    , DrainDefIndex(drainDefIndex)\n{\n    PTarget.SetPItem((CBaseObject*)target);\n}\n'%(c,c))
# 3b. 0x008BBB10 (the constructor without arguments of the base) is called at both places in Fable.exe and expanded nowhere: declared in the header, defined in its own row only
t=open(HI+c+'.h').read(); m=re.search(r'#ifdef FABLE_RETAIL_CCREATUREACTION_CASTWILLDRAINLIFESPELL_INLINE_CTOR\n.*?#else\n(.*?)#endif\n',t,re.S)
if m: open(HI+c+'.h','w').write(t[:m.start()]+m[1]+t[m.end():])
for a in [x[:8] for x in os.listdir(A+'e') if x.endswith('.cpp')]:
    t=rd(a); u=t.replace('#define FABLE_RETAIL_CCREATUREACTION_CASTWILLDRAINLIFESPELL_INLINE_CTOR\n','')
    if a=='008bbb10':
        u=re.sub(r'// CCreatureAction_CastWillDrainLifeSpell\'s \(0x012645EC\)\. The two zero stores.*?\n(//[^\n]*\n)*?//\n','// CCreatureAction_CastWillDrainLifeSpell\'s (0x012645EC). The base is CCombatActionBase itself (RTTI); Level and DrainDefIndex are +0x114 and +0x118.\n',u,flags=re.S); u=u.replace('CCreatureActionBase(150) through the inlined spell-action base','CCombatActionBase(150)').replace('0x00857E40 CCreatureActionBase::CCreatureActionBase(long)','0x00857E40 CCombatActionBase::CCombatActionBase(long)')
        i=u.find('namespace {\n')
        if i>=0: u=u[:i]+'%s::%s()\n    : CCombatActionBase(150)\n    , Level(0)\n    , DrainDefIndex(0)\n{\n}\n'%(c,c)
    if u!=t: w(a,u)
# 4. CCreatureAction_SummonerFlameSlice: a table of 0x006F5C10 that the list does not have (its rows were right one by one, the prototype's table was not)
f3=X+'SummonerFlameSlice'; o=subprocess.check_output(['git','-C',W,'show','HEAD:rebuild/include/engine/'+f3+'.h']).decode('latin-1'); assert '\r' not in o
b='    %s() : CCombatActionBase(150) { }\n'%f3; assert o.count(b)==1
o=o.replace(b,b+"""#ifdef FABLE_RETAIL_VT_%s
    // Off by default (account C, 2026-12-25): the other virtual functions of the class (Ego_r.pdb and FableWin.pdb class record); FinishAction has its own switch below.
    virtual CCreatureActionBase* Clone() const;
    virtual void Initialise();
    virtual void PerformAction();
    virtual void FrameUpdate();
    virtual bool IsToFaceTargetAtStart() const;
#endif
"""%f3.upper())
if 'FABLE_STATIC_ASSERT(' in o:
    L_=subprocess.check_output(['git','-C',W,'show','HEAD:rebuild/include/engine/'+f3+'.h']).decode('latin-1').split('\n'); q={l:i+1 for i,l in enumerate(L_)}
    o='\n'.join(l.replace('FABLE_STATIC_ASSERT(','FABLE_STATIC_ASSERT_AT(%d, '%q[l]) if l.startswith('FABLE_STATIC_ASSERT(') else l for l in o.split('\n'))
open(HI+f3+'.h','w',encoding='latin-1').write(o)
t=rd('006f5c10'); d='#define FABLE_RETAIL_VT_%s\n'%f3.upper()
if d not in t: k='#define FABLE_RETAIL_VT_CCREATUREACTION_SUMMONERDIE\n'; assert t.count(k)==1; w('006f5c10',t.replace(k,k+d))
print(len(os.listdir(A+'e')),'rows')
