A='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_SIG_4/e/'
def e(a,*p):
    t=open(A+a+'.cpp',encoding='latin-1').read()
    for o,n in p: assert t.count(o)==1,(a,o,t.count(o)); t=t.replace(o,n)
    open(A+a+'.cpp','w',encoding='latin-1').write(t)
C='// Class (account C, 2026-12-26): the shared headers in place of the local copies; the class table 0x01259E44 has retail\'s 81 slots.\n'
for a in ('00857e40','00857f30','00858030'): e(a,('#define FABLE_RETAIL_CCREATUREACTIONBASE_PRIORITYCTOR\n',C+'#define FABLE_RETAIL_CCREATUREACTIONBASE_PRIORITYCTOR\n'))
Q='// Leaf: ??0CCombatActionBase\n'
e('00857e40',(Q,'// Leaf: ??0CCombatActionBase@@IAE@J@Z\n'),('the strike-state initialiser @ 0x008561C0 (manifest','ResetStrikeState @ 0x008561C0 (manifest'),('is propagated; it is a CCombatActionBase member)','is propagated; it is a CCombatActionBase member; its name is descriptive)'),
 ("//          the vector's end-of-storage word as an STLport alloc-proxy member with its own ctor -- a plain third word\n//          schedules `lea ebp,[esi+100h]` one store early),\n","//          the vector's end-of-storage word),\n"),('and calls the initialiser.','and calls ResetStrikeState.'))
for a in ('00857f30','00858030'): e(a,('the strike-state initialiser @ 0x008561C0.','ResetStrikeState @ 0x008561C0 (descriptive name).'),('sibling constructor CCombatActionBase(CThingCreatureBase*) @','sibling constructor CCombatActionBase(long) @'))
e('00857f30',(Q,'// Leaf: ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z\n'))
e('0066a880',('// Retail: Fable.exe','// Leaf: ?Clone@CCombatAction_GenericResponseToDrain@@UBEPAVCCreatureActionBase@@XZ\n// Retail: Fable.exe'),('Drain::Clone() --','Drain::Clone() const --'))
e('0087fd20',("the kick vector = sum of both things' (+0xc - +0x18) vectors, and the +0x12c float from the creature's virtual slot 81 on its +0x60 object's slot 70 result","Movement = the sum of both things' last steps (Position - OldPosition), MaxRunningSpeed = the creature's GetMaxRunningSpeed for its facing vector"),
 ('; the creature\'s +0x60 object\'s virtual\n//   slot 70 (+0x118, fills a C3DVector out-parameter and returns it), the creature\'s virtual slot 81 (+0x144, float).','; CTCPhysicsBase::GetFacingVector() const\n//   (virtual, slot 70, +0x118), CThingCreatureBase::GetMaxRunningSpeed(const C3DVector&) const (virtual, slot 81, +0x144).'),
 ('// Layout: KickVector +0x120, KickValue +0x12c (retail); the +0x60 object of a thing has two C3DVectors at +0xc and +0x18.','// Layout: Movement +0x120, MaxRunningSpeed +0x12c (retail); CThing::PhysicsTC +0x60, CTCPhysicsBase::Position +0xc, OldPosition +0x18.'),
 ("is evaluated first); the position out-parameter is a\n//   block-scoped local so it shares the frame with the vector temporaries (sub esp,24h).","is evaluated first); the facing vector is a\n//   temporary that shares the frame with the vector temporaries (sub esp,24h)."),
 ('//   was PAV / PAV. The base call 0x00857F30 keeps the spelling this row bound (not this entry\'s address).','//   was PAV / PAV.'))
e('00880120',('// Leaf: ??0CCombatAction_KickThingOnGround\n','// Leaf: ??0CCombatAction_KickThingOnGround@@QAE@ABV0@@Z\n'),("//          x",'') if 0 else ('0x18 bytes narrower, so a local model is used. The vectors copy word by word through eax/ecx/edx,\n// the shape of separate scalar members (a struct member would copy through `lea` base registers).','0x18 bytes narrower. The vectors copy word by word through eax/ecx/edx (the inline copy constructor of C3DVector).'))
e('008801c0',('3 dword members copied\n','the three floats of StabPos copied\n// Leaf: ??0CCombatAction_StabThing@@QAE@ABV0@@Z\n'),('the 3 trailing dword\n// members are copied in declaration order; `this` is returned. Member types are not\n// recoverable beyond their size (`long`). One','the three words of\n// StabPos (C3DVector, +0x114) are copied in declaration order; `this` is returned. One'))
e('008eda90',('No engine header declares the class (NF533-1). Was','Was'),("the default name is a named local\n//          (its address is re-taken for the SetAnimName push, as retail).","the default name is a\n//          temporary whose address is taken again for the SetCombatAnimation push, as in retail."),('`thing ? thing : owner`','`other ? other : &owner`'),('`if (animName == "")`','`if (animationName == "")`'))
e('00693dc0',('''struct CBaseIntelligentPointer {
 virtual ~CBaseIntelligentPointer(); //0x00A01C10
 void* PData;
 CBaseIntelligentPointer(); //0x00A01B10
 void SetPItem(CThingCreatureBase*); //0x00A01B90
};
// Actual typed-pointer native single-slot vtables: Thing1238C6C->4A9710;Creature123E7D8->4D6915.
struct CIntelligentPointer_CThing : CBaseIntelligentPointer {
 CIntelligentPointer_CThing() {}
};
struct CIntelligentPointer_CThingCreatureBase : CBaseIntelligentPointer {
 CIntelligentPointer_CThingCreatureBase() {}
 CIntelligentPointer_CThingCreatureBase(CThingCreatureBase* p) {SetPItem(p);}
};
''','''#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32   // the deleting destructor of the CThingCreatureBase pointer built for size, as at its home 0x004D6915
// The typed pointers of the shared header: one-slot class tables CThing 0x01238C6C -> 0x004A9710, CThingCreatureBase 0x0123E7D8 -> 0x004D6915.
#include "engine/CIntelligentPointer.h"
'''),(' public: CIntelligentPointer_CThingCreatureBase PCreature;',' public: CIntelligentPointer<CThingCreatureBase> PCreature;'),(' CIntelligentPointer_CThing PItemRemoved;',' CIntelligentPointer<CThing> PItemRemoved;'),
 ('CActionVector<CIntelligentPointer_CThing>','CActionVector<CIntelligentPointer<CThing> >'),('extern long g_NextCreatureActionID; //0x013BA8B4\n',''),(' ActionID=g_NextCreatureActionID;\n ++g_NextCreatureActionID;',' ActionID=StaticCurrentActionID;\n ++StaticCurrentActionID;'),
 (' void SetAnimation(const CAnimationEntry&,float,float); //0x00693030\n',' void SetAnimation(const CAnimationEntry&,float,float); //0x00693030\nprivate:\n static long StaticCurrentActionID; //0x013BA8B4\npublic:\n'))
import subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'
P='rebuild/include/engine/CCreatureAction_SummonerFlameSlice.h'
t=subprocess.run(['git','-C',S+'wt_cb2_g','show','HEAD:'+P],capture_output=True).stdout.decode('latin-1'); o='    CCreatureAction_SummonerFlameSlice() : CCombatActionBase(150) { }\n#endif\n'; assert t.count(o)==1
t=t.replace(o,o+'''#ifdef FABLE_RETAIL_CCREATUREACTION_SUMMONERFLAMESLICE_TARGETCTOR
    // Off by default (account C, 2026-12-26): the constructor with a target (Ego_r.pdb, FableWin.pdb), out of line in Fable.exe. Declaration only.
    CCreatureAction_SummonerFlameSlice(CThingCreatureBase& owner, CThing& target);   // 0x008CBCA0
#endif
''')
open(A+'../inc/engine/CCreatureAction_SummonerFlameSlice.h','w',encoding='latin-1').write(t)
b=open(A+'008cbca0.cpp',encoding='latin-1').read(); h=b[:b.index('class CThingCreatureBase;')]
D='CCHARSTRING BASE_OBJECT DEF_CLASS_BASE CTHING CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CINTELLIGENTPOINTER CCOUNTEDPOINTER C3DVECTOR CCREATUREACTIONBASE CCREATUREACTIONBASE_FULL_MEMBERS KRAKEN_ROAR CCREATUREACTION_SUMMONERFLAMESLICE_PROTOTYPE VT_CCREATUREACTION_SUMMONERFLAMESLICE CCREATUREACTION_SUMMONERFLAMESLICE_FINISHACTION CCREATUREACTION_SUMMONERFLAMESLICE_CTOR_DECLARED CCREATUREACTION_SUMMONERFLAMESLICE_TARGETCTOR VT_CCOMBATACTIONBASE'.split()
h+="// Class (account C, 2026-12-26): the shared headers in place of the local copies; the class table has retail's 81 slots.\n"
open(A+'008cbca0.cpp','w',encoding='latin-1').write(h+''.join('#define FABLE_RETAIL_%s\n'%d for d in D)+''.join('#include "%s"\n'%x for x in ('fable_string.h','stlport/fable_containers.h','engine/CThingCreatureBase.h','engine/CCreatureActionBase.h','engine/CCombatActionBase.h','engine/CCreatureAction_SummonerFlameSlice.h'))+'''CCreatureAction_SummonerFlameSlice::CCreatureAction_SummonerFlameSlice(CThingCreatureBase& owner, CThing& target)
    : CCombatActionBase(owner, target, 150, CSoundPair())
    , PObstruction()
{
}
''')
