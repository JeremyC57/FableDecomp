// CCombatAction_KickThingOnGround::CCombatAction_KickThingOnGround(CThingCreatureBase& creature, CThing& target) -- base action (code 150, zeroed sound pair), Movement = the sum of both things' last steps (Position - OldPosition), MaxRunningSpeed = the creature's GetMaxRunningSpeed for its facing vector
// Leaf: ??0CCombatAction_KickThingOnGround@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z
// NF123 (2026-11-20, q4749): in-place respell of this row's own model to Ego_r.pdb 0x00843590 + FableWin.pdb 0x02876CD0
//   ??0CCombatAction_KickThingOnGround@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z (both by reference; the landed caller 0x007ECE20 binds it);
//   was PAV / PAV.
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0087FD20, 205 bytes (208 with padding), `ret 8`; vtable 0x01277D3C.
// Callees: CCombatActionBase::CCombatActionBase(owner, thing, code, sound) 0x00857F30; CTCPhysicsBase::GetFacingVector() const
//   (virtual, slot 70, +0x118), CThingCreatureBase::GetMaxRunningSpeed(const C3DVector&) const (virtual, slot 81, +0x144).
// Layout: Movement +0x120, MaxRunningSpeed +0x12c (retail); CThing::PhysicsTC +0x60, CTCPhysicsBase::Position +0xc, OldPosition +0x18.
// Shape: C3DVector operator-/operator+ inline, returning by value; the sum is assigned as a dword block. The target's
//   difference is the left operand (the right one, the creature's, is evaluated first); the facing vector is a
//   temporary that shares the frame with the vector temporaries (sub esp,24h).
// Class (account C, 2026-12-26): the shared headers in place of the local copies; the class table has retail's 81 slots.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_LASTPOSITION
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CCOMBATACTION_KICKTHINGONGROUND_VIRTUAL_MODEL
#define FABLE_RETAIL_CCOMBATACTION_KICKTHINGONGROUND_CTOR
#define FABLE_RETAIL_CCOMBATACTION_KICKTHINGONGROUND_VECTOR_MEMBERS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCombatAction_KickThingOnGround.h"
CCombatAction_KickThingOnGround::CCombatAction_KickThingOnGround(CThingCreatureBase& creature, CThing& thing)
    : CCombatActionBase(creature, thing, 150, CSoundPair())
{
    Movement = (thing.GetPhysicsTC()->GetPosition() - thing.GetPhysicsTC()->GetLastPosition())
             + (creature.GetPhysicsTC()->GetPosition() - creature.GetPhysicsTC()->GetLastPosition());
    MaxRunningSpeed = creature.GetMaxRunningSpeed(creature.GetPhysicsTC()->GetFacingVector());
}
