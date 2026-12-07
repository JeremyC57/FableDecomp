// CCombatSequenceWhisperStrafeAround::Create(CThingCreatureBase&, CThingCreatureBase&) -- the factory CCombatManager::RegisterCombatSequences registers:
//   `return new CCombatSequenceWhisperStrafeAround(creature, target);` with the inline constructor expanded (CCombatSequenceBase ctor, then the vtable)
// Leaf: ?Create@CCombatSequenceWhisperStrafeAround@@SIPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008B61D0, 50 bytes, static __fastcall (ecx = creature, edx = target): operator new(0x28) 0x00BFEA1A, null
//   test, ??0CCombatSequenceBase@@QAE@AAVCThingCreatureBase@@0@Z 0x008B0AB0, vtable 0x01279FDC; 0 when the allocation fails.
// Name: Ego_r.pdb 0x008EDE70 + FableWin.pdb 0x02A362F0 ?Create@CCombatSequenceWhisperStrafeAround@@SIPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z
//   (public static). The registered factory of COMBAT_SEQUENCE_WHISPER_STRAFE_AROUND (binder 0x008B0D10, ported in this run).
// Port + respell (agent BEH51, 2026-12-07, run uCS; the BEH50 uFC form): was the made-up free __fastcall
//   ?Alloc_CCombatSequenceWhisperStrafeAround@@YIPAUCCombatSequenceWhisperStrafeAround@@PAVCThingCreatureBase@@0@Z over row-local models (the made-up class name WhisperStrafeAround; retail RTTI and both PDBs name CCombatSequenceWhisperStrafeAround) (bound in the
//   binder as the made-up ?CreateSeqWhisperStrafeAround@@YIPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z). Now the static member on the shared header
//   engine/CCombatSequenceWhisperStrafeAround.h (_VIRTUAL_MODEL + _INLINE_CTOR + the new declaration-only _CREATE).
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
#define FABLE_RETAIL_CCOMBATSEQUENCEWHISPERSTRAFEAROUND_VIRTUAL_MODEL
#define FABLE_RETAIL_CCOMBATSEQUENCEWHISPERSTRAFEAROUND_INLINE_CTOR
#define FABLE_RETAIL_CCOMBATSEQUENCEWHISPERSTRAFEAROUND_CREATE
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
#include "engine/CCombatSequenceWhisperStrafeAround.h"

CCombatSequenceBase* CCombatSequenceWhisperStrafeAround::Create(CThingCreatureBase& creature, CThingCreatureBase& target)
{
    return new CCombatSequenceWhisperStrafeAround(creature, target);
}
