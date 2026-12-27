// NScript::CQ_BountyHuntScript::CBH_Hostage1::Init() -- bounty-hunt hostage 1 setup: disable opinion reaction 34, spawn the parent's WatchForHostage1Killed watcher on this thing, mark it scared and make it a villager-hostage opinion source
// Revisit: inline-depth -- `#pragma inline_depth(0)` stands only around the constructor of CSpawnedFunc1: Fable.exe calls the copy 0x004ABE90 and the destructor
//   0x004AA840 of CScriptThing inside the constructor it expands here, and expands the copy at the call. The natural form (no pragma) and the row flags /d2inlS1..40 and
//   /d2inlT14..200 do not give the function (2026-12-27); same form as the landed 0x00F083A0 (docs/pipeline/INLINE_DEPTH_REVISIT.md).
// Leaf: ?Init@CBH_Hostage1@CQ_BountyHuntScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D167C0, length 352 bytes (plain `ret`; vtable slot 2 = Init of the entity
//          script contract). Same TU family and model as the landed CAT_Phase3Archer::Init @ 0x00D169E0.
// Callees: the game interface's slots 617 EntitySetOpinionReactionEnabled, 496 EntitySetAsScared, 622 EntitySetAsOpinionSource (cgsi_slots_aligned.tsv), CCharString(const char*, long) @ 0x0099EBF0 /
//          operator+ @ 0x0099F570 / ~CCharString @ 0x0099EAE0, operator new @ 0x00BFEA1A (0x48-byte CSpawnedFunc1<CQ_BountyHuntScript,
//          CScriptThing>, vtable 0x012CA5E0), CSpawnedFuncBase ctor @ 0x00CDD450, CScriptThing copy ctor @ 0x004ABE90 / ~CScriptThing
//          @ 0x004AA840, the parent script's Add(CSpawnedFuncBase*, const CCharString&) @ 0x00CB7E50 (manifest
//          "CGuiVarTransferStruct::Add" is propagated); the function of the thread is 0x00D16920.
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
    void WatchForHostage1Killed(CScriptThing thing);
    class CBH_Hostage1;
};
class CQ_BountyHuntScript::CBH_Hostage1 {
public:
    CGameScriptInterface* Game;                          // +0x04
    CScriptThing Me;                                     // +0x08
    CQ_BountyHuntScript* ParentClass;                    // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                 // +0x18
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
void CQ_BountyHuntScript::CBH_Hostage1::Init()
{
    Game->EntitySetOpinionReactionEnabled(Me, (EOpinionReactionType)34, false);
    ParentClass->AddSpawnedFunction(new CSpawnedFunc1<CQ_BountyHuntScript, CScriptThing>(CCharString("ParentClass.") + CCharString("WatchForHostage1Killed"), 0, ParentClass, &CQ_BountyHuntScript::WatchForHostage1Killed, Me), CCharString(""));
    Game->EntitySetAsScared(Me, true);
    Game->EntitySetAsOpinionSource(Me, "OPINION_SOURCE_VILLAGER_HOSTAGE");
}
}
