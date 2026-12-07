// CCombatSequence_WillPhysicalShield::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: the implicit ~CCombatSequence_WillPhysicalShield
//   (CCombatSequenceBase::~CCombatSequenceBase 0x008B0A60) expanded, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCCombatSequence_WillPhysicalShield@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008B5480, 30 bytes. Identity: slot 0 of vftable 0x0127A364 (RTTI .?AVCCombatSequence_WillPhysicalShield@@ : CCombatSequenceBase).
// Name: Ego_d.pdb carved names only (one PDB, used as proven) ??_GCCombatSequence_WillPhysicalShield@@UAEPAXI@Z; FableWin lists its ??_E / ??1.
// Port + respell (agent BEH46, 2026-12-07, run uDG; landing beh45 ruling 1, the uLC2 binders): was the made-up ?ScalarDeletingDestructor@CCombatSequence_WillPhysicalShield@@QAEPAXI@Z over a
//   row-local struct whose made-up ?Dtor@CCombatSequence_WillPhysicalShield@@QAEXXZ bound the base destructor 0x008B0A60; now the member the compiler emits for the shared
//   header class (the BEH45 uCT form): the unnamed-namespace helper constructs the class through the new FABLE_RETAIL_CCOMBATSEQUENCE_WILLPHYSICALSHIELD_INLINE_CTOR, so
//   its vtable store emits the vtable and this ??_G (the helper is internal, no address). Callees ??1CCombatSequenceBase@@UAE@XZ 0x008B0A60 (bound),
//   ??3@YAXPAX@Z 0x00BFE9BC.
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
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_CTOR
#define FABLE_RETAIL_CCOMBATSEQUENCE_WILLPHYSICALSHIELD_VIRTUAL_MODEL
#define FABLE_RETAIL_CCOMBATSEQUENCE_WILLPHYSICALSHIELD_INLINE_CTOR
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
#include "engine/CCombatSequence_WillPhysicalShield.h"

namespace {
CCombatSequenceBase* EmitWillPhysicalShieldDeletingDestructor(CThingCreatureBase& creature, CThingCreatureBase& target)
{
    return new CCombatSequence_WillPhysicalShield(creature, target);
}
}
