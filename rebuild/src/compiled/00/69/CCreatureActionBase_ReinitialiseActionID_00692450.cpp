// CCreatureActionBase::ReinitialiseActionID() -- give the action a fresh id: ActionID = the class's static counter, then advance the counter
// Leaf: ?ReinitialiseActionID@CCreatureActionBase@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00692450, out of line (called by CCombatSequenceBase::GetNextActionInSequence 0x008B0780).
// Agent BEH44 (2026-12-07, run uSB): port + respell. Was the free __fastcall stand-in ?CCreatureActionBase_ReinitialiseActionID@@YIXPAVCCreatureActionBase@@@Z
//   over the made-up global ?g_actionid@@3KA; now the member Ego_r.pdb (0x00518DA0) + FableWin.pdb (0x01DB53C0)
//   ?ReinitialiseActionID@CCreatureActionBase@@QAEXXZ and its private static counter ?StaticCurrentActionID@CCreatureActionBase@@0JA (Ego_d carved PUB32 only: one PDB,
//   0x013BA8B4), declared by engine/CCreatureActionBase.h's new add-only FABLE_RETAIL_CCREATUREACTIONBASE_REINITIALISEACTIONID opt-in.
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
#define FABLE_RETAIL_CCREATUREACTIONBASE_REINITIALISEACTIONID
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

void CCreatureActionBase::ReinitialiseActionID()
{
    ActionID = StaticCurrentActionID;
    ++StaticCurrentActionID;
}
