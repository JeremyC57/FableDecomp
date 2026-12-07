// CCreatureAction_WalkOutOf::CCreatureAction_WalkOutOf(CThingCreatureBase&, CThingCreatureBase&) -- the out-of-line constructor: CCombatActionBase(creature, target, 250, CSoundPair()), the vtable, then SetCombatAnimation("ST_WALK_OUT_OF")
// Leaf: ??0CCreatureAction_WalkOutOf@@QAE@AAVCThingCreatureBase@@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009083A0, 95 bytes, thiscall; vtable 0x0128EBA4.
// Name: FableWin.pdb only (one PDB, used as proven; 0x02B426D0) ??0CCreatureAction_WalkOutOf@@QAE@AAVCThingCreatureBase@@0@Z (public, user-declared).
// Callees: ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z 0x00857F30,
//   CCharString::CCharString(const char*, long) 0x0099EBF0, ?SetCombatAnimation@CCombatActionBase@@QAEXABVCCharString@@@Z 0x008574D0, CCharString::~CCharString 0x0099EAE0.
// Port + respell (agent BEH48, 2026-12-07, run uAC3): was the pointer form ??0CCreatureAction_WalkOutOf@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z over a row-local
//   class; now the PDB reference form on the shared action header (FABLE_RETAIL_CCREATUREACTION_WALKOUTOF_VIRTUAL_MODEL + _CTOR,
//   in the NEW hand-written header of this run (landing beh46 ruling 2 form)) defined out of line, as the BEH46 uOC row 0x008BFBE0. Its only caller 0x00907D00 (this run) now calls this spelling.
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
#define FABLE_RETAIL_CCREATUREACTION_WALKOUTOF_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_WALKOUTOF_CTOR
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
#include "engine/CCreatureAction_WalkOutOf.h"

CCreatureAction_WalkOutOf::CCreatureAction_WalkOutOf(CThingCreatureBase& creature, CThingCreatureBase& target)
    : CCombatActionBase(creature, target, 250, CSoundPair())
{
    CCharString name("ST_WALK_OUT_OF");
    SetCombatAnimation(name);
}
