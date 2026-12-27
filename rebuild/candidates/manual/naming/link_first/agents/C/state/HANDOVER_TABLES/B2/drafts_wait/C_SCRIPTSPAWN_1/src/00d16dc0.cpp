// NScript::CQ_BountyHuntScript::CBH_GangLeader::Init() -- reset the gang leader's hit count, stage flags and health marks, then register the parent bounty-hunt script's WatchForLeaderKilled and WatchForDecapitation callbacks
// Revisit: inline-depth -- `#pragma inline_depth(0)` stands only around the constructor of CSpawnedFunc1: Fable.exe calls the copy 0x004ABE90 and the destructor
//   0x004AA840 of CScriptThing inside the constructor it expands here, and expands the copy at the call. The natural form (no pragma) and the row flags /d2inlS1..40 and
//   /d2inlT14..200 do not give the function (2026-12-27); same form as the landed 0x00F083A0 (docs/pipeline/INLINE_DEPTH_REVISIT.md).
// Leaf: ?Init@CBH_GangLeader@CQ_BountyHuntScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D16DC0, length 519 bytes (vtable 0x012CA5CC).
// Callees: operator new @ 0x00BFEA1A (0x48), CCharString(const char*, long) @ 0x0099EBF0 / ~CCharString @ 0x0099EAE0,
//          operator+ @ 0x0099F570, CSpawnedFuncBase ctor @ 0x00CDD450, CScriptThing copy @ 0x004ABE90 / dtor
//          @ 0x004AA840, CQ_BountyHuntScript::Add @ 0x00CB7E50. Strings "ParentClass." 0x012C9934,
//          "WatchForLeaderKilled" 0x012CA694, "WatchForDecapitation" 0x012CA67C, "" 0x0122D70E. Spawned-func vtable
//          0x012CA5E0, callbacks 0x00D17090 / 0x00D16FD0.
#include <new>
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CScriptBase.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CSpawnedFunc1.h"
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
namespace NScript {
class CQ_SunnyvaleMasterData;
class CQ_BountyHuntScript : public CScriptBase {
public:
    void WatchForLeaderKilled(CScriptThing thing);
    void WatchForDecapitation(CScriptThing thing);
    class CBH_GangLeader;
};
class CQ_BountyHuntScript::CBH_GangLeader {
public:
    CGameScriptInterface* Game;                          // +0x04
    CScriptThing Me;                                     // +0x08
    CQ_BountyHuntScript* ParentClass;                    // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                 // +0x18
    long HitCount;                                       // +0x1c
    bool Stage1Done;                                     // +0x20
    bool Stage2Done;
    bool Stage3Done;
    bool Stage4Done;
    float HealthInitial;                                 // +0x24
    float HealthCurrent;                                 // +0x28
private:
    virtual void Init();
};
}
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
template<> FABLE_FORCEINLINE CSpawnedFunc1<NScript::CQ_BountyHuntScript, CScriptThing>::CSpawnedFunc1(
    const CCharString& name, unsigned long id, NScript::CQ_BountyHuntScript* pclass,
    void (NScript::CQ_BountyHuntScript::*func)(CScriptThing), CScriptThing par1)
    : CSpawnedFuncBase(name, id), Func(func), PClass(pclass), Par1(par1) { }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
namespace NScript {
void CQ_BountyHuntScript::CBH_GangLeader::Init()
{
    HitCount = 0;
    HealthInitial = 0;
    HealthCurrent = 0;
    Stage1Done = false;
    Stage2Done = false;
    Stage3Done = false;
    Stage4Done = false;
    ParentClass->AddSpawnedFunction(new CSpawnedFunc1<CQ_BountyHuntScript, CScriptThing>(CCharString("ParentClass.") + CCharString("WatchForLeaderKilled"), 0, ParentClass, &CQ_BountyHuntScript::WatchForLeaderKilled, Me), CCharString(""));
    ParentClass->AddSpawnedFunction(new CSpawnedFunc1<CQ_BountyHuntScript, CScriptThing>(CCharString("ParentClass.") + CCharString("WatchForDecapitation"), 0, ParentClass, &CQ_BountyHuntScript::WatchForDecapitation, Me), CCharString(""));
}
}
