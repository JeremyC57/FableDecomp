// CCreatureAction_InterruptableMidAttack::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: the implicit ~CCreatureAction_InterruptableMidAttack
//   (CCombatActionBase::~CCombatActionBase) expanded, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCCreatureAction_InterruptableMidAttack@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F7FB0, 30 bytes. Identity: slot 0 of vtable 0x01262EDC (RTTI .?AVCCreatureAction_InterruptableMidAttack@@).
// Name: FableWin.pdb only (one PDB) ??_GCCreatureAction_InterruptableMidAttack@@UAEPAXI@Z; the BEH44 OnCreate objects emit this COMDAT pick-any with bytes EQ (vtgate2).
// Port + respell (agent BEH45, 2026-12-07, run uCT): was the made-up free __fastcall stand-in
//   ?CCreatureAction_InterruptableMidAttack_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_InterruptableMidAttack@@HI@Z (BEH44 NAME_FIXES); now the member the compiler emits
//   for the shared header class (the 0x006F8010 CombatIdle form): the unnamed-namespace helper constructs the class through the header's
//   FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLEMIDATTACK_INLINE_CTOR, so its vtable store emits the vtable and this ??_G (the helper is internal, no address).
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
#define FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLEMIDATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLEMIDATTACK_INLINE_CTOR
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
#include "engine/CCreatureAction_InterruptableMidAttack.h"

namespace {
CCreatureActionBase* EmitInterruptableMidAttackDeletingDestructor(CThingCreatureBase& creature, CThing& target)
{
    return new CCreatureAction_InterruptableMidAttack(creature, target);
}
}
