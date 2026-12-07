// CCreatureAction_TrollSwipe::CCreatureAction_TrollSwipe(CThingCreatureBase& creature, CThingCreatureBase& target) -- the out-of-line COMDAT copy of the inline constructor: CCombatActionBase(creature, target, 150, CSoundPair()), then the vtable
// Leaf: ??0CCreatureAction_TrollSwipe@@QAE@AAVCThingCreatureBase@@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009081F0, 58 bytes, thiscall; vtable 0x0128E654.
// Name: FableWin.pdb 0x02B41080 only (one PDB, used as proven) (public, user-declared).
// Port + respell (agent BEH45, 2026-12-07, run uCT): was the made-up pointer form ??0CCreatureAction_TrollSwipe@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z over a row-local class
//   (BEH44 NAME_FIXES); now the reference form on the shared action header (declaration-only opt-in FABLE_RETAIL_CCREATUREACTION_TROLLSWIPE_CTOR,
//   the VIRTUAL_MODEL class) defined out of line, as the COMDAT the OnCreate callers' inline expansion leaves behind. Callee
//   ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z 0x00857F30 (Ego_r + FableWin; bound, witness 0x00906380).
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
#define FABLE_RETAIL_CCREATUREACTION_TROLLSWIPE_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_TROLLSWIPE_CTOR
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
#include "engine/CCreatureAction_TrollSwipe.h"

CCreatureAction_TrollSwipe::CCreatureAction_TrollSwipe(CThingCreatureBase& creature, CThingCreatureBase& target)
    : CCombatActionBase(creature, target, 150, CSoundPair())
{
}
