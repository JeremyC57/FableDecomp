// CCreatureAction_GenericLeaderCommand::CCreatureAction_GenericLeaderCommand(CThingCreatureBase& creature, CThingCreatureBase& target) -- the out-of-line constructor: CCombatActionBase(creature, target, 50, CSoundPair()), then the vtable
// Leaf: ??0CCreatureAction_GenericLeaderCommand@@QAE@AAVCThingCreatureBase@@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008BFB80, 55 bytes, thiscall; vtable 0x0127F75C.
// Name: Ego_r.pdb 0x008F7DD0 + FableWin.pdb 0x02A029D0 ??0CCreatureAction_GenericLeaderCommand@@QAE@AAVCThingCreatureBase@@0@Z (public, user-declared).
// Port + respell (agent BEH46, 2026-12-07, run uOC): was the pointer form ??0CCreatureAction_GenericLeaderCommand@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z over a row-local
//   class; now the PDB reference form on the shared action header (FABLE_RETAIL_CCREATUREACTION_GENERICLEADERCOMMAND_VIRTUAL_MODEL + the new declaration-only
//   FABLE_RETAIL_CCREATUREACTION_GENERICLEADERCOMMAND_CTOR) defined out of line, as the BEH45 uCT LeapBack / TrollSwipe rows. Callee
//   ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z 0x00857F30 (Ego_r + FableWin; bound).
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
#define FABLE_RETAIL_CCREATUREACTION_GENERICLEADERCOMMAND_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_GENERICLEADERCOMMAND_CTOR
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
#include "engine/CCreatureAction_GenericLeaderCommand.h"

CCreatureAction_GenericLeaderCommand::CCreatureAction_GenericLeaderCommand(CThingCreatureBase& creature, CThingCreatureBase& target)
    : CCombatActionBase(creature, target, 50, CSoundPair())
{
}
