exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_MODETAB_2/mk2.py').read())
import shutil
IG=N+'inc/engine/'
def edit(h,subs,base=None):     # header edit: line-neutral only where the asserts have numbers (FABLE_STATIC_ASSERT_AT carries its own)
    t=open((base or HI)+h,encoding='latin-1',newline='').read(); nl='\r\n' if '\r\n' in t else '\n'; t=t.replace('\r\n','\n')
    for a,b in subs: assert t.count(a)==1,(h,a,t.count(a)); t=t.replace(a,b)
    open(IG+h,'w',encoding='latin-1',newline='').write(t.replace('\n',nl))
OPT='    // Opt-in (account C, %s, %%s): %%s\n'%D
# CAnimFilterOf2Groups: the constructor's body
edit('CAnimFilterOf2Groups.h',[('    CAnimFilterOf2Groups(const CCharString& group1, const CCharString& group2);          // 0x0073E9D0\n',
 '#ifdef FABLE_RETAIL_CANIMFILTEROF2GROUPS_INLINE_CTOR\n'+OPT%('rows 0x0073FEA0, 0x009380E0, 0x009381B0','the constructor 0x0073E9D0 with its body; retail expands it in those rows (the call of 0x0073E040 stands in them).')
 +'    CAnimFilterOf2Groups(const CCharString& group1, const CCharString& group2) { SetCurrentGroupNames(group1, group2); }\n#else\n    CAnimFilterOf2Groups(const CCharString& group1, const CCharString& group2);          // 0x0073E9D0\n#endif\n')])
for r in ('0073fea0','009380e0','009381b0'):
    f=N+'e/'+r+'.cpp'; t=open(f,encoding='latin-1').read(); t=t.replace(CS+'#include','#define FABLE_RETAIL_CANIMFILTEROF2GROUPS_INLINE_CTOR\n'+CS+'#include'); t='\n'.join(re.sub(r'Layout: no active mode/filter/string shared headers exist\. ','Layout: ',l) for l in t.split('\n')); open(f,'w',encoding='latin-1').write(t)
# DragonHover: Filter for the derived class
edit('NCreatureMode_CModeDragonHover.h',[('private:\n    CAnimFilterOfGroup Filter;\n','#ifdef FABLE_RETAIL_NCREATUREMODE_CMODEDRAGONHOVER_FILTER_PROTECTED\n'+OPT%('the constructors 0x008D8620 / 0x008D86E0 of CModeDragonFireBeam','the derived class assigns Filter (the filter store at +0x68 stands in both). Access only.')
 +'protected:\n#else\nprivate:\n#endif\n    CAnimFilterOfGroup Filter;\n')])
FB=('class CModeDragonFireBeam : public CModeDragonHover {\npublic:\n'+ct('CModeDragonFireBeam','008D8620')+ct('CModeDragonFireBeam','008D86E0','CThing& thing, CThing& target, float seconds')+v('008E3850',GT,1)+v('008E0780',FU,3)+v('008D6A50',OA,5)+v('008DBB00',OD,6)
  +'private:\n'+mem('long Timer','+0x80')+mem('CIntelligentPointer<CThing> PBeamWeaponEffect','+0x84')+mem('long LastExplodeFrame','+0x8c')+mem('bool BeamActive','+0x90')+'};\n')
hdr('CModeDragonFireBeam',0x94,'// Table 0x01285900; names Ego_r.pdb + FableWin.pdb. Slots 2 and 4 are CModeDragonHover\'s.\n'+NEED,FB,IPH+HV.replace('#define','#define')+'#define FABLE_RETAIL_NCREATUREMODE_CMODEDRAGONHOVER_FILTER_PROTECTED\n#include "engine/NCreatureMode_CModeDragonHover.h"\n')
c='CModeDragonFireBeam'
def der(c,p,b,call,i=''): return '%s::%s(%s)\n    : CModeDragonHover(%s)%s\n{\n%s}\n'%(c,c,p,call,i,b)
row('008d8620',c,FL+IP,H(c),der(c,'CThing& thing','    Filter = CAnimFilterOfGroup("FIRE_BEAM");   // literal @ 0x012858F0\n','thing',', Timer(0)'),nt(c)); noSB('008d8620')
row('008d86e0',c,FL+IP,H(c)+MG,der(c,'CThing& thing, CThing& target, float seconds','    Filter = CAnimFilterOfGroup("FIRE_BEAM");   // literal @ 0x012858F0\n    Timer = (long)(seconds * CMainGameComponent::GetConstantFPS());\n','thing, target'),nt(c)); noSB('008d86e0')
# ScreamerAggressive: the two-argument constructor
c='CModeScreamerAggressive'
edit('NCreatureMode_CModeScreamerAggressive.h',[('    CModeScreamerAggressive(CThing& thing);\n    virtual unsigned long GetType() const;','    CModeScreamerAggressive(CThing& thing);\n#ifdef FABLE_RETAIL_NCREATUREMODE_CMODESCREAMERAGGRESSIVE_TARGET_CTOR\n'
 +OPT%('row 0x0096DD10','Ego_r.pdb + FableWin.pdb ??0CModeScreamerAggressive@NCreatureMode@@QAE@AAVCThing@@0@Z. Declaration only.')+'    CModeScreamerAggressive(CThing& thing, CThing& target);              // 0x0096DD10\n#endif\n    virtual unsigned long GetType() const;')])
VT='#define FABLE_RETAIL_NCREATUREMODE_CMODESCREAMERAGGRESSIVE_VTABLE\n'
def emit(c): return ('namespace {\n// Fidelity: scaffolding, not retail (NF542; the NF535-1 / NF537-3 / NF540 W3 form, as 0x00550A70): this internal, never-called use makes\n//   VC7.1 emit the constructor as a pick-any COMDAT, so the copies are one symbol at link. That retail compiled it inline is not proven (DEBT).\n'
  '#pragma inline_depth(0)\nvoid Emit%sConstructor(void* where, CThing& thing)\n{\n    new (where) NCreatureMode::%s(thing);\n}\n#pragma inline_depth()\n}\n'%(c,c))
def app(r,t):
    f=N+'e/'+r+'.cpp'; x=open(f,encoding='latin-1').read(); x=x.rstrip('\n')+'\n'+t; open(f,'w',encoding='latin-1').write(x)
row('007412b0',c,FL+IP+VT,H(c)+'#include <new>                                         // placement new (the scaffolding use below)\n',cbody(c,'',', Filter("SCREAMER_AGGRESSIVE")',pre='inline '),nt(c)); app('007412b0',emit(c))
FO='#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR\n#define FABLE_RETAIL_CCHARSTRING_GETCRC\n'
row('0096dd10',c,FO+IP+VT+'#define FABLE_RETAIL_NCREATUREMODE_CMODESCREAMERAGGRESSIVE_TARGET_CTOR\n',H(c),cbody(c,'',', Filter("SCREAMER_AGGRESSIVE"), PTarget(&target)',p='CThing& thing, CThing& target'),nt(c))
# ScorpionKing
c='CModeScorpionKingVulnerable'; row('008d8120',c,FL+IP+'#define FABLE_RETAIL_CMODESCORPIONKINGVULNERABLE_PASS22_IMPLICIT_DTOR\n','#include "engine/CThingCreatureBase.h"\n'+H(c)+'#include <new>                                         // placement new (the scaffolding use below)\n',
  cbody(c,'',', Filter("VULNERABLE")','    PCreature = (CThingCreatureBase*)&thing;\n',pre='inline '),nt(c)); app('008d8120',emit(c))
c='CModeScorpionKingTailPlunge'; row('008d81f0',c,FL+IP,'#include "engine/CThingCreatureBase.h"\n'+H(c),cbody(c,'',', Filter("TAIL_PLUNGE")','    PCreature = (CThingCreatureBase*)&thing;\n'),nt(c)); noSB('008d81f0')
c='CModeScorpionKingExhausted'
put('008d82b0',c,NC+SB+FL+INC+'class CThingCreatureBase;\nnamespace NCreatureMode {\nclass %s : public CModeStandBase {\npublic:\n'%c+ct(c,'008D82B0')+v('008E3800',GT,1)+v('008E10E0',FU,3)+v('008E3810',GA,4)+v('008DA2E0',OA,5)+v('008DA3B0',OD,6)
  +'private:\n'+mem('long RecoveryCount','+0x68 (not touched by the constructor)')+mem('CAnimFilterOfGroup Filter','+0x6c')+mem('CThingCreatureBase* PCreature','+0x78')+mem('bool bRecovering','+0x7c')+'};\n'+cbody(c,'',', Filter("EXHAUSTED"), PCreature((CThingCreatureBase*)&thing)')+'}\n',NOTE%(tb(c),12))
c='CModeCreatureIsProjectile'
put('008d7d60',c,NC+SB+FL+INC+'#include "engine/C3DVector.h"\nnamespace NCreatureMode {\nclass %s : public CModeStandBase {\npublic:\n'%c+ct(c,'008D7D60')+v('008E3640',GT,1)+v('008E1670',FU,3)+v('008E3650',GA,4)+v('008D6690',OA,5)+v('008D90B0',OD,6)
  +'private:\n'+mem('C3DVector StartThrow','+0x68 (not touched by the constructor)')+mem('CAnimFilterOfGroup Filter','+0x74')+mem('unsigned long OldTargetFlags','+0x80 (not touched by the constructor)')+mem('CThing* PThrower','+0x84')+'};\n'+cbody(c,'',', Filter("HELP_I_AM_A_PROJECTILE"), PThrower(&thing)')+'}\n',NOTE%(tb(c),12))
# Briar Rose
c='CModeBriarRoseTeleportInvulnerable'
put('008c35d0',c,NC+SB+FL+IP+INC+IPH+'class CThingCreatureBase;\nnamespace NCreatureMode {\nclass %s : public CModeStandBase {\npublic:\n'%c+ct(c,'008C35D0','CThing& thing, CThingCreatureBase& target')+v('008C3680',GT,1)+v('008E8830',FU,3)+v('008C3690',GA,4)+v('008E7A00',OA,5)+v('008E7850',OD,6)+v('008C36A0','bool IsRemoveOnDeactivate() const',11)
  +'private:\n'+F68+mem('long Timer','+0x74')+mem('CIntelligentPointer<CThingCreatureBase> PTarget','+0x78')+mem('CIntelligentPointer<CThing> PEffect','+0x80')+'};\n'+cbody(c,'',', Filter("INVULNERABLE"), PTarget(&target)',p='CThing& thing, CThingCreatureBase& target')+'}\n',NOTE%(tb(c),12))
c='CModeBriarRoseTeleportIntangible'
edit('NCreatureMode_CModeBriarRoseTeleportIntangible.h',[('protected:\n    CAnimFilterOfGroup AnimFilter;','#ifdef FABLE_RETAIL_NCREATUREMODE_CMODEBRIARROSETELEPORTINTANGIBLE_VTABLE\n'
  +OPT%('rows 0x008C3700 and 0x008C37C0, which emit the class table 0x0128026C','slots 4 to 6, names Ego_r.pdb + FableWin.pdb. Declarations only.')+v('008C37A0',GA,4)+v('008E7B90',OA,5)+v('008E7CF0',OD,6)+'#endif\nprotected:\n    CAnimFilterOfGroup AnimFilter;')])
TV='#define FABLE_RETAIL_NCREATUREMODE_CMODEBRIARROSETELEPORTINTANGIBLE_VTABLE\n'
row('008c3700',c,FL+IP+TV,H(c),cbody(c,'',', AnimFilter("INTANGIBLE"), PTarget(&target)',p='CThing& thing, CThingCreatureBase& target'),nt(c))
c='CModeBriarRoseConcentrate'; AD='#define FABLE_RETAIL_CMODEBRIARROSECONCENTRATE_ALLOC_DECLS\n#define FABLE_RETAIL_NCREATUREMODE_CMODEBRIARROSECONCENTRATE_CTOR\n'
row('00741ee0',c,FL+IP+AD,'#include "stlport/fable_containers.h"\n'+H(c),cbody(c,'',', Filter("POWER_UP"), Timer(0), Imposter(false)'),nt(c))
row('008e78c0',c,FL+IP+AD,'#include "stlport/fable_containers.h"\n'+H(c),cbody(c,'',', Filter("POWER_UP"), PTarget(&target), Imposter(imposter)',p='CThing& thing, CThingCreatureBase& target, bool imposter'),nt(c))
