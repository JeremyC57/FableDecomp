// CCombatSequence_BanditIdleNear::Create(CThingCreatureBase&, CThingCreatureBase&) -- the factory CCombatManager::RegisterCombatSequences registers:
//   `return new CCombatSequence_BanditIdleNear(creature, target);` with the inline constructor expanded (CCombatSequenceBase ctor, then the vtable)
// Leaf: ?Create@CCombatSequence_BanditIdleNear@@SIPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008B5790, 50 bytes, static __fastcall (ecx = creature, edx = target): operator new(0x28) 0x00BFEA1A, null
//   test, ??0CCombatSequenceBase@@QAE@AAVCThingCreatureBase@@0@Z 0x008B0AB0, vtable 0x0127930C; 0 when the allocation fails.
// Name: Ego_r.pdb 0x008ED430 + FableWin.pdb 0x02A31370 ?Create@CCombatSequence_BanditIdleNear@@SIPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z
//   (public static). The registered factory of COMBAT_SEQUENCE_BANDIT_IDLE_SHORT (binder 0x008B0D10, ported in this run).
// Port + respell (agent BEH51, 2026-12-07, run uCS; the BEH50 uFC form): was the made-up free __fastcall
//   ?Alloc_CCombatSequence_BanditIdleNear@@YIPAUCCombatSequence_BanditIdleNear@@PAVCThingCreatureBase@@0@Z over row-local models (the made-up class name BanditIdleShort; retail RTTI and both PDBs name CCombatSequence_BanditIdleNear) (bound in the
//   binder as the made-up ?CreateSeqBanditIdleShort@@YIPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z). Now the static member on the shared header
//   engine/CCombatSequence_BanditIdleNear.h (_VIRTUAL_MODEL + _INLINE_CTOR + the new declaration-only _CREATE).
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
#define FABLE_RETAIL_CCOMBATSEQUENCE_BANDITIDLENEAR_VIRTUAL_MODEL
#define FABLE_RETAIL_CCOMBATSEQUENCE_BANDITIDLENEAR_INLINE_CTOR
#define FABLE_RETAIL_CCOMBATSEQUENCE_BANDITIDLENEAR_CREATE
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
#include "engine/CCombatSequence_BanditIdleNear.h"

CCombatSequenceBase* CCombatSequence_BanditIdleNear::Create(CThingCreatureBase& creature, CThingCreatureBase& target)
{
    return new CCombatSequence_BanditIdleNear(creature, target);
}
