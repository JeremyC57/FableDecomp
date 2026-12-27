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
// CV_AssassinAttacksScript::WatchForQuestComplete @ 0x00E39650 (CSpawnedFunc vtable 0x012E35C4).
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
//   class-keyed); the class is the one of engine/CV_AssassinAttacksScript.h.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CV_ASSASSINATTACKSSCRIPT_WATCHFORQUESTCOMPLETE
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "stlport/fable_containers.h"
#include "engine/fable_script_def_global.h"
#include "engine/CSpawnedFunc.h"
#include "engine/CV_AssassinAttacksScript.h"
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
    AddSpawnedFunction(new CSpawnedFunc<CV_AssassinAttacksScript>("WatchForQuestComplete", 0, this,
                                                                   &NScript::CV_AssassinAttacksScript::WatchForQuestComplete),
                       CCharString("", -1));
}
