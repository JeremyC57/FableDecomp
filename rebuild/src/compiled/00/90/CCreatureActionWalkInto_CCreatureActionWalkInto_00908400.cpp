// CCreatureAction_WalkInto::CCreatureAction_WalkInto(CThingCreatureBase&, CThingCreatureBase&) -- the out-of-line constructor: CCombatActionBase(creature, target, 250, CSoundPair()), the vtable, then SetCombatAnimation("ST_WALK_INTO")
// Leaf: ??0CCreatureAction_WalkInto@@QAE@AAVCThingCreatureBase@@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00908400, 95 bytes, thiscall; vtable 0x0128ECFC.
// Name: FableWin.pdb only (one PDB, used as proven; 0x02B428B0) ??0CCreatureAction_WalkInto@@QAE@AAVCThingCreatureBase@@0@Z (public, user-declared).
// Callees: ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z 0x00857F30,
//   CCharString::CCharString(const char*, long) 0x0099EBF0, ?SetCombatAnimation@CCombatActionBase@@QAEXABVCCharString@@@Z 0x008574D0, CCharString::~CCharString 0x0099EAE0.
// Port + respell (agent BEH48, 2026-12-07, run uAC3): was the pointer form ??0CCreatureAction_WalkInto@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z over a row-local
//   class; now the PDB reference form on the shared action header (FABLE_RETAIL_CCREATUREACTION_WALKINTO_VIRTUAL_MODEL + _CTOR,
//   a new declaration-only opt-in of this run, in the generated VIRTUAL_MODEL class) defined out of line, as the BEH46 uOC row 0x008BFBE0. Its only caller 0x00907D00 (this run) now calls this spelling.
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
#define FABLE_RETAIL_CCREATUREACTION_WALKINTO_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_WALKINTO_CTOR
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
#include "engine/CCreatureAction_WalkInto.h"

CCreatureAction_WalkInto::CCreatureAction_WalkInto(CThingCreatureBase& creature, CThingCreatureBase& target)
    : CCombatActionBase(creature, target, 250, CSoundPair())
{
    CCharString name("ST_WALK_INTO");
    SetCombatAnimation(name);
}
