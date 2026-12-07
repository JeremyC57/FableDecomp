// CCombatSequence_WillForcePushLongRange::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: the implicit ~CCombatSequence_WillForcePushLongRange
//   (CCombatSequenceBase::~CCombatSequenceBase 0x008B0A60) expanded, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCCombatSequence_WillForcePushLongRange@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008B53D0, 30 bytes. Identity: slot 0 of vftable 0x0127A30C (RTTI .?AVCCombatSequence_WillForcePushLongRange@@ : CCombatSequenceBase).
// Name: Ego_d.pdb carved names only (one PDB, used as proven) ??_GCCombatSequence_WillForcePushLongRange@@UAEPAXI@Z.
// Port + respell (agent BEH49, 2026-12-07, run uFP; the BEH46 uDG form, row 0x008B5480): was the made-up ?ScalarDeletingDestructor@CCombatSequence_WillForcePushLongRange@@QAEPAXI@Z over a
//   row-local struct whose made-up ?Dtor@CCombatSequence_WillForcePushLongRange@@QAEXXZ reached the base destructor 0x008B0A60; now the member the compiler emits for the shared
//   header class: the unnamed-namespace helper constructs the class through the new FABLE_RETAIL_CCOMBATSEQUENCE_WILLFORCEPUSHLONGRANGE_INLINE_CTOR, so its vtable store emits the
//   vtable and this ??_G (the helper is internal, no address); its six made-up slot selves are ported in this run. Callees ??1CCombatSequenceBase@@UAE@XZ 0x008B0A60 (bound), ??3@YAXPAX@Z 0x00BFE9BC.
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
#define FABLE_RETAIL_CCOMBATSEQUENCE_WILLFORCEPUSHLONGRANGE_VIRTUAL_MODEL
#define FABLE_RETAIL_CCOMBATSEQUENCE_WILLFORCEPUSHLONGRANGE_INLINE_CTOR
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
#include "engine/CCombatSequence_WillForcePushLongRange.h"

namespace {
CCombatSequenceBase* EmitWillForcePushLongRangeDeletingDestructor(CThingCreatureBase& creature, CThingCreatureBase& target)
{
    return new CCombatSequence_WillForcePushLongRange(creature, target);
}
}
