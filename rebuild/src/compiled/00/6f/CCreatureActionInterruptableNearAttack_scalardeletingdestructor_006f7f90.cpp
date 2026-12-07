// CCreatureAction_InterruptableNearAttack::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: the implicit ~CCreatureAction_InterruptableNearAttack
//   (CCombatActionBase::~CCombatActionBase) expanded, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCCreatureAction_InterruptableNearAttack@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F7F90, 30 bytes. Identity: slot 0 of vtable 0x01262D94 (RTTI .?AVCCreatureAction_InterruptableNearAttack@@).
// Name: FableWin.pdb only (one PDB) ??_GCCreatureAction_InterruptableNearAttack@@UAEPAXI@Z (0x023F2BA0); the 0x00908C80 OnCreate object (run uOC2) emits this COMDAT pick-any.
// Port + respell (agent BEH46, 2026-12-07, run uOC2): was the made-up free __fastcall stand-in
//   ?CCreatureAction_InterruptableNearAttack_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_InterruptableNearAttack@@HI@Z; now the member the compiler emits for the shared header class (the BEH45 uCT
//   0x006F7FD0 form): the unnamed-namespace helper constructs the class through the header's FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLENEARATTACK_INLINE_CTOR,
//   so its vtable store emits the vtable and this ??_G (the helper is internal, no address).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_MAZE_DEFENSIVE_MELEE_PASS27
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLENEARATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLENEARATTACK_INLINE_CTOR
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CCreatureAction_InterruptableNearAttack.h"

namespace {
CCreatureActionBase* EmitInterruptableNearAttackDeletingDestructor(CThingCreatureBase& creature, CThing& target)
{
    return new CCreatureAction_InterruptableNearAttack(creature, target);
}
}
