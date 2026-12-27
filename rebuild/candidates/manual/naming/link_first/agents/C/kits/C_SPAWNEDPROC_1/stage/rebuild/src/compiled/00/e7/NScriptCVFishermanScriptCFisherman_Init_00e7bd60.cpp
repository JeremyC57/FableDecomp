// NScript::CV_FishermanScript::CFisherman::Init() -- the fisherman entity's Init
// Revisit: inline-depth -- byte-exact, but reached with #pragma inline_depth regions retail most likely never wrote; redo pragma-free once the retail mechanism is found (owner 2026-11-02; docs/pipeline/INLINE_DEPTH_REVISIT.md).
// Leaf: ?Init@CFisherman@CV_FishermanScript@NScript@@EAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCPPointerInfo members References->RefCount are the header CCPPointerInfo's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E7BD60, 680 bytes, thiscall, plain `ret` (private virtual, entity vtable slot 2).
// Identity (proven): slot 2 (Init) of the CFisherman entity vtable 0x012EA0B4, stored by the landed CFisherman::Alloc
//   0x00E7B7B0; FableWin.pdb names ?Init@CFisherman@CV_FishermanScript@NScript@@EAEXXZ. The spawned member is
//   ?NPCAttitudeProcess@CV_FishermanScript@NScript@@QAEXVCScriptThing@@@Z 0x00E7C010 under "ParentClass." + "NPCAttitudeProcess".
//   Catalog label CScriptGameResourceObjectScriptedThingBase_HandleFishermanNPCLogic is wrong.
// Callees: CGameScriptInterface slots 517 EntitySetAsKillable, 72 GetThingWithScriptName, 472 EntityTeleportToThing, 474
//   EntitySetFacingAngle, 426 CloseDoor; CScriptThing slot GetAngleXY (virtual), copy 0x004ABE90 / ~CScriptThing 0x004AA840,
//   ~CBaseClass 0x0099A2E0, operator new 0x00BFEA1A (0x48) / delete 0x00BFE9BC, CCharString 0x0099EBF0 / 0x0099EAE0, operator+
//   0x0099F570, CSpawnedFuncBase(const CCharString&, unsigned long) 0x00CDD450, CScriptBase::AddSpawnedFunction 0x00CB7E50.
// Data: CSpawnedFunc1<CV_FishermanScript, CScriptThing> vtable 0x012EA164, "MK_FI_FISHER" 0x012EA194, "FishermanHutDoor"
//   0x012CA4E0, "ParentClass." 0x012C9934, "NPCAttitudeProcess" 0x012EA180, "" 0x0122D70E.
// Layout (retail = Ego_r.pdb - 0x14): HeroHasSavedFishermanFromWasps +0x49, FishermanMustRunAway +0x50; CFisherman: Game +4,
//   Me +8, ParentClass +0x14.
// Shape (family L139, landed 0x00E0DAA0): `#pragma inline_depth(1)`, so the member copy of Me in the expanded CSpawnedFunc1 constructor is the
//   out-of-line 0x004ABE90.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CSpawnedFunc1.h"
#include "engine/CV_FishermanScript.h"
using NScript::CV_FishermanScript;

#pragma inline_depth(1)

void NScript::CV_FishermanScript::CFisherman::Init()
{
    ParentClass->FishermanMustRunAway = false;
    Game->EntitySetAsKillable(Me, false, true);
    if (!ParentClass->HeroHasSavedFishermanFromWasps) {
        Game->EntityTeleportToThing(Me, Game->GetThingWithScriptName("MK_FI_FISHER"), false);
        Game->EntitySetFacingAngle(Me, Game->GetThingWithScriptName("MK_FI_FISHER").GetAngleXY(), true);
        Game->CloseDoor(Game->GetThingWithScriptName("FishermanHutDoor"));
    }
    ParentClass->AddSpawnedFunction(new CSpawnedFunc1<CV_FishermanScript, CScriptThing>(CCharString("ParentClass.") + CCharString("NPCAttitudeProcess"), 0, ParentClass, &CV_FishermanScript::NPCAttitudeProcess, Me), CCharString(""));
}
