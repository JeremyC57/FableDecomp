// CV_AssassinAttacksScript::Init() -- reset the assassin-attack state and the five region records (names and limits from the script def), then spawn the WatchForQuestComplete thread
// Leaf: ?Init@CV_AssassinAttacksScript@NScript@@UAEXXZ
// NF64 (round 7, q10639): the local vector stand-in replaced by stlport/fable_containers.h std::vector<long>; resize kept out of line
//   (FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE), binding ?resize@?$vector@JV?$allocator@J@std@@@std@@QAEXIABJ@Z at 0x004428F0 (landed self row).
// Naming wave 29 (family sfbh): engine/CSpawnedFuncBase.h now carries retail's implicit destructor and the real CCharString /
//   CCountedPointer<const NScript::CPredicateBase> members; header contract met here: engine/CCountedPointer.h included before it.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E39540, length 268 bytes.
// Callees: CCharString::operator=(const char*) @ 0x0099EFE0, vector<long>::resize(size_t, const long&) @ 0x004428F0,
// CCharString::operator=(const CCharString&) @ 0x0099EFB0, operator new @ 0x00BFEA1A, CSpawnedFuncBase::CSpawnedFuncBase(
// const CCharString&, unsigned long) @ 0x00CDD450, CScriptBase::AddSpawnedFunction(CSpawnedFuncBase*, const CCharString&)
// @ 0x00CB7E50, CCharString(const char*, long) @ 0x0099EBF0 / ~CCharString @ 0x0099EAE0; the thread runs
// CV_AssassinAttacksScript::WatchForQuestComplete @ 0x00E39650 (CSpawnedFunc0 vtable 0x012E35C4).
// Globals: pGlobalScriptDef @ 0x0143E90C (region names CArray<CCharString> +0x3cc, region limits CArray<long> +0x3d8);
// strings 0x0122D70E "", 0x012E3838 "WatchForQuestComplete".
// Layout (retail = Ego_r.pdb - 0x14, the 12-byte vector): RegionIndex +0x48, AssassinObjectCount +0x4c, Activated +0x50,
// RegionOfMostRecentKill +0x54, RegionInfo[5] +0x58 (RegionData {name, count, max, assassinActive}, 16 bytes),
// RegionKillCounts +0xa8, QuestComplete +0xb4, RewardsGiven +0xb5, GivenQuestCard +0xb6.
// Shape: the landed CQ_FireHeartScript::CheckCompletion 0x00D3AD60 spawn idiom (the thread name an implicit conversion
// that exists only when operator new succeeded, guarded by a flag bit; the empty region name an explicit temporary);
// the resize fill value is a `0` temporary in the frame; the def is re-read for the second array after the store.
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); this row's class is now declared there (wrapped, struct->class). Same bytes.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"                              // CCharString (agentNF60: was a local stand-in)

void* __cdecl operator new(unsigned int size);          // 0x00BFEA1A

// Layout: CSpawnedFuncBase is the retail polymorphic suspendable-process chain from the shared headers
//   (FABLE_RETAIL_SUSPENDABLE_PROCESS opt-in: CSpawnedFuncBase : CSuspendableProcessMicrothread : CASuspendableProcess :
//   CBaseClassNonCopyable : CBaseClass, 0x34 bytes, vtable 0x012C2F9C; ctor 0x00CDD450).
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#include "engine/CCountedPointer.h"                     // CCountedPointer<T> for CSpawnedFuncBase::PPredicate (header contract)
#include "engine/CSpawnedFuncBase.h"

template <class T> struct CSpawnedFunc0 : CSpawnedFuncBase {
    void (T::*Func)();                                  // +0x34
    T* PClass;                                          // +0x38
    CSpawnedFunc0(const CCharString& name, unsigned long id, T* pclass, void (T::*func)())
        : CSpawnedFuncBase(name, id), Func(func), PClass(pclass) {}
    virtual void SuspendableProcess() { (PClass->*Func)(); }
};

#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#include "stlport/fable_containers.h"

// agentNF60: AssassinAttackRegionNames / Limits (+0x3cc / +0x3d8, local CRetailVector stand-ins) -> AssassinLocationName / AssassinRegionKillCount (std::vector) through operator[].
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/fable_script_def_global.h"          // pGlobalScriptDef 0x0143E90C (CDefPointer<const CScriptDef>; agentNF60: was a local CScriptDef model and `CScriptDef* pGlobalScriptDef`)

// CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptBase.h"
struct RegionData {
    CCharString name;                                   // +0x00
    long        count;                                  // +0x04
    long        max;                                    // +0x08
    bool        assassinActive;                         // +0x0c
};
enum AA_LocationIdentifier { AA_LOCATION_NONE = 0 };
namespace NScript {
class CV_AssassinAttacksScript : public CScriptBase {
public:
    void*                 GSI;                          // +0x40
    void*                 PMasterData;                  // +0x44
    AA_LocationIdentifier RegionIndex;                  // +0x48
    long                  AssassinObjectCount;          // +0x4c
    bool                  Activated;                    // +0x50
    CCharString           RegionOfMostRecentKill;       // +0x54
    RegionData            RegionInfo[5];                // +0x58
    std::vector<long>   RegionKillCounts;             // +0xa8
    bool                  QuestComplete;                // +0xb4
    bool                  RewardsGiven;                 // +0xb5
    bool                  GivenQuestCard;               // +0xb6
    void Init();
    void WatchForQuestComplete();                       // 0x00E39650
};
} // namespace NScript
using NScript::CV_AssassinAttacksScript;

void NScript::CV_AssassinAttacksScript::Init()
{
    AssassinObjectCount = 0;
    Activated = false;
    RegionOfMostRecentKill = "";
    QuestComplete = false;
    RewardsGiven = false;
    GivenQuestCard = false;
    RegionKillCounts.resize(5, 0);
    for (long i = 0; i < 5; ++i) {
        RegionInfo[i].count = 0;
        RegionInfo[i].max = pGlobalScriptDef->AssassinRegionKillCount[i];
        RegionInfo[i].name = pGlobalScriptDef->AssassinLocationName[i];
        RegionInfo[i].assassinActive = false;
    }
    AddSpawnedFunction(new CSpawnedFunc0<CV_AssassinAttacksScript>("WatchForQuestComplete", 0, this,
                                                                   &NScript::CV_AssassinAttacksScript::WatchForQuestComplete),
                       CCharString("", -1));
}