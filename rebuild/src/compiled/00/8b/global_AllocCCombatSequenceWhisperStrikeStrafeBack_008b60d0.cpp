// CCombatSequenceWhisperStrikeStrafeBack::Create(CThingCreatureBase&, CThingCreatureBase&) -- the factory CCombatManager::RegisterCombatSequences registers:
//   `return new CCombatSequenceWhisperStrikeStrafeBack(creature, target);` with the inline constructor expanded (CCombatSequenceBase ctor, then the vtable)
// Leaf: ?Create@CCombatSequenceWhisperStrikeStrafeBack@@SIPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008B60D0, 50 bytes, static __fastcall (ecx = creature, edx = target): operator new(0x28) 0x00BFEA1A, null
//   test, ??0CCombatSequenceBase@@QAE@AAVCThingCreatureBase@@0@Z 0x008B0AB0, vtable 0x01279E9C; 0 when the allocation fails.
// Name: Ego_r.pdb 0x008EDD70 + FableWin.pdb 0x02A35B40 ?Create@CCombatSequenceWhisperStrikeStrafeBack@@SIPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z
//   (public static). The registered factory of COMBAT_SEQUENCE_WHISPER_STRIKE_STRAFE_BACK (binder 0x008B0D10, ported in this run).
// Port + respell (agent BEH51, 2026-12-07, run uCS; the BEH50 uFC form): was the made-up free __fastcall
//   ?Alloc_CCombatSequenceWhisperStrikeStrafeBack@@YIPAUCCombatSequenceWhisperStrikeStrafeBack@@PAVCThingCreatureBase@@0@Z over row-local models (the made-up class name WhisperStrikeStrafeBack; retail RTTI and both PDBs name CCombatSequenceWhisperStrikeStrafeBack) (bound in the
//   binder as the made-up ?CreateSeqWhisperStrikeStrafeBack@@YIPAVCCombatSequenceBase@@AAVCThingCreatureBase@@0@Z). Now the static member on the shared header
//   engine/CCombatSequenceWhisperStrikeStrafeBack.h (_VIRTUAL_MODEL + _INLINE_CTOR + the new declaration-only _CREATE).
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
#define FABLE_RETAIL_CCOMBATSEQUENCEWHISPERSTRIKESTRAFEBACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CCOMBATSEQUENCEWHISPERSTRIKESTRAFEBACK_INLINE_CTOR
#define FABLE_RETAIL_CCOMBATSEQUENCEWHISPERSTRIKESTRAFEBACK_CREATE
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
#include "engine/CCombatSequenceWhisperStrikeStrafeBack.h"

CCombatSequenceBase* CCombatSequenceWhisperStrikeStrafeBack::Create(CThingCreatureBase& creature, CThingCreatureBase& target)
{
    return new CCombatSequenceWhisperStrikeStrafeBack(creature, target);
}
