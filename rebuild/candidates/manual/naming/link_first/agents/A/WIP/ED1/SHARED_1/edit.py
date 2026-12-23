"""edit.py : the source edits of kit E1_SHARED_1 on a clean worktree (run in $W). Every replacement must hit exactly the stated number of times."""
import glob,re,sys
def p(a,t=False): return glob.glob('rebuild/%s/*/*/*_%s%s.cpp'%('tests' if t else 'src/compiled',a,'_test' if t else ''))[0]
rd=lambda f:open(f,encoding='utf-8',errors='surrogateescape',newline='').read()
def wr(f,s): open(f,'w',encoding='utf-8',errors='surrogateescape',newline='').write(s)
def sub(s,o,n,k=1):
    assert s.count(o)==k,(o,s.count(o)); return s.replace(o,n)
NOTE='// Name: generated, link-only. Nothing in Fable.exe refers to this deleting destructor, and the PDB objects of its neighbours give only candidates.\n//   It calls ~%s on this: the class itself and every class whose first member is a %s compile alike, so the class stays open.\n'
CS='004509f8 004b75e0 004b77e0 006f8fa0 0073d7a0 0077e0a0 009a9940 00a3f730 00a6e570 00cd22a4'.split(); WS='0043dd40'.split(); TS='0043f960 004852d1 005d8135 00a606f0'.split()
for a in CS+WS:
    c='CCharString' if a in CS else 'CWideString'; f=p(a); s=rd(f); new='ScalarDeletingDestructor_'+a
    old='CLandscapeBackgroundPatch_ScalarDeletingDestructor' if a=='00cd22a4' else 'CLandscapeBackgroundPatch_vector_deleting_destructor'
    if a!='00cd22a4':
        s=sub(s,old+'(CLandscapeBackgroundPatch* self',new+'(void* self')
        if a=='004133a0': s=sub(s,'class CLandscapeBackgroundPatch;\n','')
        elif a=='004509f8':
            s=sub(s,'struct CInner { int a; };\n',''); s,n=re.subn(r'class CLandscapeBackgroundPatch \{.*?\n\};\n\n','',s,flags=re.S); assert n==1
        elif a=='0043dd40': s=sub(s,'class CLandscapeBackgroundPatch { public: void* vftable; };\n','')
        else: s=sub(s,"class CLandscapeBackgroundPatch { public:\n// Leaf: `vector_deleting_destructor'\n    void* vftable;\n};\n\n","// Leaf: `vector_deleting_destructor'\n")
    else: s=sub(s,old+'(',new+'(')
    s=sub(s,"// Leaf: `vector_deleting_destructor'\n",'// Leaf: ?%s@@YIPAXPAXHI@Z\n'%new+NOTE%(c,c)); assert 'CLandscape' not in s; wr(f,s)
T='''// Behaviour test for 0x%(A)s, on the row's own code: the deleting destructor destroys the string at this, frees this when bit 0 of flags is set, returns this.
#include "../src/compiled/%(src)s"
#include <cstdio>
#include <cstdlib>
static int g_destroyed = 0, g_freed = 0;
static void* g_destroyedAt = 0;
static void* g_freedAt = 0;
static void* g_watched = 0;
%(c)s::~%(c)s() { ++g_destroyed; g_destroyedAt = this; }
void __cdecl operator delete(void* p) { if (p == g_watched) { ++g_freed; g_freedAt = p; if (g_destroyed != 3) g_freed = 99; } else std::free(p); }
static void* Call(void* object, unsigned int flags) { return %(call)s; }
int main()
{
    long storage[2] = { 1, 2 };
    g_watched = storage;
    if (Call(storage, 0) != storage || g_destroyed != 1 || g_destroyedAt != storage || g_freed != 0) { std::printf("%(a)s FAIL flags 0\\n"); return 1; }
    g_destroyedAt = 0;
    if (Call(storage, 2) != storage || g_destroyed != 2 || g_destroyedAt != storage || g_freed != 0) { std::printf("%(a)s FAIL flags 2\\n"); return 1; }
    if (Call(storage, 3) != storage || g_destroyed != 3 || g_freed != 1 || g_freedAt != storage) { std::printf("%(a)s FAIL flags 3\\n"); return 1; }
    if (storage[0] != 1 || storage[1] != 2) { std::printf("%(a)s FAIL storage\\n"); return 1; }
    std::printf("%(pass)s\\n");
    return 0;
}
'''
CAT=open('rebuild/build_candidates.ps1').read()
for a in CS+WS+TS:   # the qualified call: the unqualified one makes cl add an unused copy ??_GCCharString / ??_GCWideString
    c='CCharString' if a in CS else 'CWideString'; f=p(a); t=rd(f); t=sub(t,')->~%s();'%c,')->%s::~%s();'%(c,c)); wr(f,t)
def pp(a): i=CAT.index("Address = '%s'"%a); return re.search("PassPattern = '([^']*)'",CAT[i:i+900])[1]
for a in CS+WS+TS:
    n='ScalarDeletingDestructor_'+a; f=p(a,1); assert '_test.cpp' in f
    wr(f,T%{'a':a,'A':a.upper(),'c':'CCharString' if a in CS else 'CWideString','src':p(a).split('src/compiled/')[1],'call':'((T*)object)->%s(flags)'%n if a in TS else n+'(object, 0, flags)','pass':pp(a)})
for a in TS:
    f=p(a); s=rd(f); n='ScalarDeletingDestructor_'+a; s=sub(s,'void* VecDel(unsigned flags); };','void* %s(unsigned flags); };'%n); s=sub(s,'T::VecDel(',"T::%s("%n)
    s=sub(s,"// Leaf: `vector_deleting_destructor'\n",'// Leaf: ?%s@T@@QAEPAXI@Z\n'%n+NOTE%('CWideString','CWideString')); wr(f,s)
# GetPointType<leaf>
HD='''// bool CTCCameraPointDefinitionBase::GetPointType<%(c)s>(const %(c)s** point) const -- checked cast to %(what)s
// Leaf: ??$GetPointType@V%(c)s@@@CTCCameraPointDefinitionBase@@QBE_NPAPBV%(c)s@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x%(A)s, %(L)d bytes, thiscall `ret 4`; no code refers to it.
// Identity: the compare value %(v)d is %(e)s (FableWin.pdb ECameraPointType). FableWin.pdb and Ego_d.pdb have this instance in %(o)s
//   (const in FableWin's decorated name), and in retail it stands behind that object's functions (0x%(n)s and others). Was GetPointType<CTCCameraPointFixedPoint>, a label
//   copied over equal bytes.
// Model: engine/CTCCameraPointGeneralCase.h, as the landed 0x0085A680; the leaf has no shared header, and only its type constant is used here.
%(x)s#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_VTABLE
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_POINTTYPES
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_GETPOINTTYPE
#include "engine/CTCCameraPointGeneralCase.h"

class %(c)s : public CTCCameraPointDefinitionBase {
public:
    static ECameraPointType __fastcall StatGetCameraPointType() { return %(e)s; }   // FableWin.pdb ?StatGetCameraPointType@%(c)s@@SI?AW4ECameraPointType@@XZ
};

template bool CTCCameraPointDefinitionBase::GetPointType<%(c)s>(const %(c)s** point) const;
'''
AL='// Bytes: eax already holds 1 on the taken branch, so VC7.1 writes the `true` result as `mov al,al`.\n'
for a,c,w,e,v,o,n,x in (('00850780','CTCCameraPointFixedPoint','the fixed point','CAMERA_POINT_TYPE_FIXED_POINT',0,'cm_snap_to_point.obj','00850700',''),('0087b7e0','CTCCameraPointFixedDolly','the fixed dolly','CAMERA_POINT_TYPE_FIXED_DOLLY',1,'cm_fixed_dolly.obj','0087B770',AL),('0087b9f0','CTCCameraPointTrack','the camera track','CAMERA_POINT_TYPE_TRACK',3,'cm_camera_track.obj','0087B910','')):
    wr(p(a),HD%dict(L=30 if a=='00850780' else 31,c=c,what=w,e=e,v=v,o=o,n=n,x=x,A=a.upper()))
    f=p(a,1); s=rd(f); s=s.replace('CTCCameraPointFixedPoint',c); s=sub(s,'GetPointType(T** out)','GetPointType(const T** out) const'); s=sub(s,'static_cast<T*>(this)','static_cast<const T*>(this)'); s=sub(s,'    %s* out = 0;'%c,'    const %s* out = 0;'%c); s=sub(s,'GetPointType<T>:','GetPointType<%s> const:'%c); wr(f,s)
a='005ecfd0'; f=p(a); s=rd(f); s=s.replace('CTCCameraPointFixedPoint','CTCCameraPointScripted')
s=sub(s,'// Leaf: GetPointType\n','// Leaf: ??$GetPointType@VCTCCameraPointScripted@@@CTCCameraPointDefinitionBase@@QAE_NPAPAVCTCCameraPointScripted@@@Z\n')
i=s.index('across the virtual call, so it is reused'); j=s.index('// No callees except')
s=s[:i]+'''across the virtual call, so it is reused for the store.
// Identity: type id 6 is CAMERA_POINT_TYPE_SCRIPTED (FableWin.pdb ECameraPointType); all three PDBs have this instance in
// tc_tavern_game.obj (non-const in Ego_r's and FableWin's decorated names), whose functions stand on both sides of it in retail (0x005ECF70, 0x005ED070). Was
// GetPointType<CTCCameraPointFixedPoint>, a label copied over equal bytes. The shared engine/CTCCameraPointGeneralCase.h has only the
// const overload, so this row keeps its small local base class.
'''+s[j:]; wr(f,s)
f=p(a,1); s=rd(f).replace('CTCCameraPointFixedPoint','CTCCameraPointScripted'); s=sub(s,'GetPointType<T>:','GetPointType<CTCCameraPointScripted>:'); wr(f,s)
# 00737160
wr(p('00737160'),'''// bool CCombatAbilityData::GetDataType<CCombatAbilityBlockingData>(CCombatAbilityBlockingData** result) -- checked cast to the blocking data
// Leaf: ??$GetDataType@VCCombatAbilityBlockingData@@@CCombatAbilityData@@QAE_NPAPAVCCombatAbilityBlockingData@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00737160, 31 bytes, thiscall `ret 4`; no code refers to it.
// Identity: the compare is slot 3 (`call [eax+0Ch]`) == 1; slot 3 of CCombatAbilityData is GetCombatAbilityDataType and 1 is
//   COMBAT_ABILITY_DATA_BLOCK. FableWin.pdb and Ego_d.pdb have this one instance of GetDataType, in tc_combat.obj; retail's neighbours are tc_combat.obj's
//   functions (0x00737370, 0x007374F0). Was CTCCameraPointDefinitionBase::GetPointType<CTCCameraPointFixedPoint>, whose getter is slot 28.
// Bytes: eax already holds 1 on the taken branch, so VC7.1 writes the `true` result as `mov al,al`.
#define FABLE_RETAIL_CTCCOMBAT_ISTOBLOCK_MUTABLE_ITERATOR_OWNER_PASS30
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#include "engine/CCombatAbilityBlockingData.h"

template bool CCombatAbilityData::GetDataType<CCombatAbilityBlockingData>(CCombatAbilityBlockingData** result);
''')
wr(p('00737160',1),'''// Behaviour test for 0x00737160, on the row's own code: it asks slot 3 of the object's class table; type 1 stores this and returns true, any other type returns false and leaves *result alone.
#include "../src/compiled/%s"
#include <cstdio>
#include <cstdlib>
static int g_type = 0, g_calls = 0;
static void* g_askedOf = 0;
static int __fastcall AnswerType(void* self) { ++g_calls; g_askedOf = self; return g_type; }
static void __fastcall WrongSlot(void*) { std::printf("00737160 FAIL wrong slot\\n"); std::exit(1); }
int main()
{
    void* table[8]; for (int i = 0; i < 8; ++i) table[i] = (void*)&WrongSlot;
    table[3] = (void*)&AnswerType;
    void* storage[8] = { table };
    CCombatAbilityData* data = (CCombatAbilityData*)storage;
    CCombatAbilityBlockingData* const untouched = (CCombatAbilityBlockingData*)&g_type;
    for (int type = -1; type < 6; ++type) {
        CCombatAbilityBlockingData* result = untouched;
        g_type = type; g_calls = 0; g_askedOf = 0;
        const bool found = data->GetDataType(&result);
        if (found != (type == 1) || (void*)result != (type == 1 ? (void*)storage : (void*)untouched) || g_calls != 1 || g_askedOf != storage) { std::printf("00737160 FAIL type %%d\\n", type); return 1; }
    }
    std::printf("00737160_TEST PASS\\n");
    return 0;
}
'''%p('00737160').split('src/compiled/')[1])
# 0076d850
wr(p('0076d850'),'''// std::find over std::list<CIntelligentPointer<const CThing> >::const_iterator, value const CThing* -- STLport 4.6 _algo.h: forwards to __find with the iterator category
// Leaf: ??$find@U?$_List_iterator@V?$CIntelligentPointer@$$CBVCThing@@@@U?$_Const_traits@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@std@@PBVCThing@@@std@@YI?AU?$_List_iterator@V?$CIntelligentPointer@$$CBVCThing@@@@U?$_Const_traits@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@0@U10@0ABQBVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0076D850, 31 bytes, __fastcall: hidden result in ecx, the value reference in edx, the iterators on the stack; no code refers to it.
// Callee: std::__find 0x0076D760 over the same const_iterator (landed name); the iterator has no user copy constructor (the non-const twin is 0x0076D6F0),
//   so both iterators are pushed straight from their slots. FableWin.pdb's CTCEnemy unit has find over this list's const_iterator with const CThing*.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_FIND_INPUT_NOINLINE_FORWARDER
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"

typedef std::list<CIntelligentPointer<const CThing> >::const_iterator EnemyConstIterator;
template EnemyConstIterator __fastcall std::find<EnemyConstIterator, const CThing*>(EnemyConstIterator, EnemyConstIterator, const CThing* const&);
''')
f=p('0076d850',1); s=rd(f); s=sub(s,'(_global::FindThingInList)','(std::find over a const_iterator)').replace('FindThingInListImpl_0076d760','__find').replace('FindThingInList','find').replace('CThing* const& value','const CThing* const& value'); s=sub(s,'CThing* pa = &a; CThing* pb = &b; CThing* pc = &c;','const CThing* pa = &a; const CThing* pb = &b; const CThing* pc = &c;'); wr(f,s)
# 00982db0
wr(p('00982db0'),'''// CThingFilter_IsCreatureType::operator()(const CThingCreatureBase& test_thing) const -- whether the creature's type is the filter's
// Leaf: ??RCThingFilter_IsCreatureType@@QBE_NABVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00982DB0, 23 bytes; no code refers to it.
// Callee: CThingCreatureBase::GetCreatureType() const 0x00662000 (Ego_r.pdb 0x0053CE50 / FableWin.pdb 0x01D9A450).
// Identity: Ego_d.pdb and FableWin.pdb have ??RCThingFilter_IsCreatureType@@QBE_NABVCThingCreatureBase@@@Z, a compare of GetCreatureType with the
//   filter's one member. Both have it in ai_state_group_opinion_reaction_behaviours.obj, and in retail it stands directly before that object's
//   functions (0x00982DD0 HeroImitationPlayIsRunnable). Was CThingFilter_HasBuildingAsHome::operator()(const CThingAICreature&), a copied label.
// Pick-any form: the shared header defines operator() in the class, so the copy is pick-any, as retail's is.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_CREATURETYPE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingFilter_IsCreatureType.h"

namespace {
// Fidelity: scaffolding, not retail: the address of the class-inline operator(), so this unit emits it out of line. Internal to this unit.
typedef bool (CThingFilter_IsCreatureType::*TIsCreatureTypeCall)(const CThingCreatureBase&) const;
TIsCreatureTypeCall ReferenceIsCreatureTypeCall()
{
    return &CThingFilter_IsCreatureType::operator();
}
}
''')
wr(p('00982db0',1),'''// Behaviour test for 0x00982DB0, on the row's own code: true exactly when GetCreatureType of the thing is the filter's type.
#include "../src/compiled/%s"
#include <cstdio>
static int g_type = 0, g_calls = 0;
static const void* g_askedOf = 0;
ECreatureType CThingCreatureBase::GetCreatureType() const { ++g_calls; g_askedOf = this; return (ECreatureType)g_type; }
int main()
{
    static long storage[4];
    const CThingCreatureBase& thing = *(const CThingCreatureBase*)storage;
    for (int wanted = 0; wanted < 4; ++wanted)
        for (int type = 0; type < 4; ++type) {
            const CThingFilter_IsCreatureType filter((ECreatureType)wanted);
            g_type = type; g_calls = 0; g_askedOf = 0;
            if ((filter.*ReferenceIsCreatureTypeCall())(thing) != (type == wanted) || g_calls != 1 || g_askedOf != storage) { std::printf("00982db0 FAIL %%d %%d\\n", wanted, type); return 1; }
        }
    std::printf("00982db0_TEST PASS\\n");
    return 0;
}
'''%p('00982db0').split('src/compiled/')[1])
# 009e23f0
f=p('009e23f0'); s=rd(f)
s=sub(s,'// GFXToY(float) -- convert an X-axis length into the matching Y-axis length: x * render-target height / render-target width\n','// GFYToX(float) -- convert a length in virtual Y units into virtual X units for the current render target: y * render-target height / render-target width\n')
s=sub(s,'PDB: ?GFXToY@@YIMM@Z (float __fastcall GFXToY(float)).','Leaf: ?GFYToX@@YIMM@Z\n// Identity: Ego_r.pdb and FableWin.pdb have GFYToX directly after GFXToY in lib_global_tools.obj, between GFVCoordToACoord and GFGet2DDistance; retail\n//   has the same order (0x009E2330, GFXToY 0x009E23A0, this one, 0x009E2430). This is the inverse of 0x009E23A0. Was GFXToY, the name of its neighbour.')
s=sub(s,'length 64 bytes. Leaf:','length 64 bytes.\n// Leaf:'); s=sub(s,'// Leaf: ?GFXToY@@YIMM@Z\nclass','class'); s=sub(s,'fmul x','fmul y'); s=sub(s,'GFXToY(float x)','GFYToX(float y)'); s=sub(s,'return x * height','return y * height'); wr(f,s)
f=p('009e23f0',1); s=rd(f); s=sub(s,'GFXToY: x *','GFYToX: y *'); s=s.replace('GFXToY(float x)','GFYToX(float y)').replace('GFXToY','GFYToX'); s=sub(s,'return x * height','return y * height'); wr(f,s)
