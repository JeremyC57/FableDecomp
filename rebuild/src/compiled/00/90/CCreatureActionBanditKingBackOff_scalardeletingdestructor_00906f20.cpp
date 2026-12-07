// CCreatureAction_BanditKingBackOff::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: the implicit ~CCreatureAction_BanditKingBackOff (CCreatureAction_StrafeBackward, CCombatActionBase::~CCombatActionBase)
//   expanded, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCCreatureAction_BanditKingBackOff@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00906F20, 30 bytes. Identity: slot 0 of vtable 0x0128DA6C (RTTI .?AVCCreatureAction_BanditKingBackOff@@).
// Name: FableWin.pdb only (one PDB; 0x02B3FD50) ??_GCCreatureAction_BanditKingBackOff@@UAEPAXI@Z; the run uON2 OnCreate object emits this COMDAT pick-any with bytes EQ (vtgate2 slot 0).
// Port + respell (agent BEH47, 2026-12-07, run uGD): was the made-up free __fastcall stand-in
//   ?CCreatureAction_BanditKingBackOff_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_BanditKingBackOff@@HI@Z; now the member the compiler emits for the shared header class (the BEH45 uCT / BEH46 uOC2 form): the unnamed-namespace helper constructs
//   the class through the header's FABLE_RETAIL_CCREATUREACTION_BANDITKINGBACKOFF_INLINE_CTOR (run uON2), so its vtable store emits the vtable and this ??_G (the helper is internal, no address).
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
#define FABLE_RETAIL_CCREATUREACTION_STRAFEBACKWARD_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_STRAFEBACKWARD_CTOR
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGBACKOFF_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGBACKOFF_INLINE_CTOR
#include "engine/CCreatureAction_StrafeBackward.h"
#include "engine/CCreatureAction_BanditKingBackOff.h"

namespace {
CCreatureActionBase* EmitBanditKingBackOffDeletingDestructor(CThingCreatureBase& creature, CThingCreatureBase& target)
{
    return new CCreatureAction_BanditKingBackOff(creature, target);
}
}
