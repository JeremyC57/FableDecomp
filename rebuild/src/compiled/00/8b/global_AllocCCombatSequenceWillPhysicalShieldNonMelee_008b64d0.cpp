// CCombatSequence_WillPhysicalShieldNonMelee::Create(CThingCreatureBase&, CThingCreatureBase&) -- the factory CCombatManager::RegisterCombatSequences registers:
//   `return new CCombatSequence_WillPhysicalShieldNonMelee(creature, target);` with the inline constructor expanded (CCombatSequenceBase ctor, then the vtable)
// Leaf: ?Create@CCombatSequence_WillPhysicalShieldNonMelee@@SIPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008B64D0, 50 bytes, static __fastcall (ecx = creature, edx = target): operator new(0x28) 0x00BFEA1A, null
//   test, ??0CCombatSequenceBase@@QAE@AAVCThingCreatureBase@@0@Z 0x008B0AB0, vtable 0x0127A3B4; 0 when the allocation fails.
// Name: Ego_r.pdb 0x008EE170 + FableWin.pdb 0x02A37B60 ?Create@CCombatSequence_WillPhysicalShieldNonMelee@@SIPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z
//   (public static). The registered factory of COMBAT_SEQUENCE_WILL_PHYSICAL_SHIELD_NON_MELEE (binder 0x008B0D10, ported in this run).
// Port + respell (agent BEH51, 2026-12-07, run uCS; the BEH50 uFC form): was the made-up free __fastcall
//   ?Alloc_CCombatSequence_WillPhysicalShieldNonMelee@@YIPAUCCombatSequence_WillPhysicalShieldNonMelee@@PAVCThingCreatureBase@@0@Z over row-local models (bound in the
//   binder as the made-up ?CreateSeqWillPhysicalShieldNonMelee@@YIPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z). Now the static member on the shared header
//   engine/CCombatSequence_WillPhysicalShieldNonMelee.h (_VIRTUAL_MODEL + _INLINE_CTOR + the new declaration-only _CREATE).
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
#define FABLE_RETAIL_CCOMBATSEQUENCE_WILLPHYSICALSHIELDNONMELEE_VIRTUAL_MODEL
#define FABLE_RETAIL_CCOMBATSEQUENCE_WILLPHYSICALSHIELDNONMELEE_INLINE_CTOR
#define FABLE_RETAIL_CCOMBATSEQUENCE_WILLPHYSICALSHIELDNONMELEE_CREATE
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
#include "engine/CCombatSequence_WillPhysicalShieldNonMelee.h"

CCombatSequenceBase* CCombatSequence_WillPhysicalShieldNonMelee::Create(CThingCreatureBase& creature, CThingCreatureBase& target)
{
    return new CCombatSequence_WillPhysicalShieldNonMelee(creature, target);
}
