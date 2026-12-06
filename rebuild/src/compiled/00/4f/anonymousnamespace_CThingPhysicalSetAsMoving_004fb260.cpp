// `anonymous namespace'::CThingPhysical_SetAsMoving(CThingPhysical& thing) -- CWorldMap::Update's per-thing callback: wake the thing's physics (SetAsMoving(true)) and report whether it has one
// Leaf: ?CThingPhysical_SetAsMoving@?A0x
// Retail: Fable.exe (TLC, VC7.1) @ 0x004FB260, 20 bytes: `mov ecx,[ecx+60h] ; test ecx,ecx ; je ; push 1 ; call CTCPhysicsBase::SetAsMoving 0x006B0130 ;
//   mov al,1 ; ret` / `xor al,al ; ret` (__fastcall, the thing in ecx).
// Identity: Ego_r.pdb 0x004CE8E0 + FableWin.pdb 0x01C85220 ?CThingPhysical_SetAsMoving@?A0x37019565@@YI_NAAVCThingPhysical@@@Z (a file-local
//   function of CWorldMap's TU); the landed CWorldMap::Update 0x004FF920 passes it to ForEachInRoughArea<CThingPhysical> (reloc_bindings.tsv).
//   The Leaf is the `?A0x` prefix: the 8-hex hash depends on the build path (GOTCHAS 2026-11-24).
// Callees: CThing::GetPhysicsTC (inline: PhysicsTC +0x60, engine/CThing.h), CTCPhysicsBase::SetAsMoving(bool) 0x006B0130
//   (?SetAsMoving@CTCPhysicsBase@@QAEX_N@Z, both PDBs; landed, bound).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_SETASMOVING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CTCPhysicsBase.h"
#include "engine/CThing.h"
#include "engine/CThingPhysical.h"

namespace {
bool __fastcall CThingPhysical_SetAsMoving(CThingPhysical& thing)
{
    CTCPhysicsBase* physics = thing.GetPhysicsTC();
    if (physics) {
        physics->SetAsMoving(true);
        return true;
    }
    return false;
}
}