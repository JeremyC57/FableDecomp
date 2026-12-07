// CCreatureAction_MidAttackSide::CCreatureAction_MidAttackSide(CThingCreatureBase&, CThingCreatureBase&) -- the out-of-line constructor: CCombatActionBase(creature, target, 150, GetSoundPair(creature, "SWORD_SWING")), then the vtable
// Leaf: ??0CCreatureAction_MidAttackSide@@QAE@AAVCThingCreatureBase@@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008B8200, 87 bytes, thiscall; vtable 0x0127AB3C.
// Name: Ego_r.pdb 0x008F0F80 + FableWin.pdb 0x029FE250 ??0CCreatureAction_MidAttackSide@@QAE@AAVCThingCreatureBase@@0@Z (public, user-declared).
// Callees: CCharString::CCharString(const char*, long) 0x0099EBF0, ?GetSoundPair@CCombatActionBase@@KI?AVCSoundPair@@ABVCThingCreatureBase@@ABVCCharString@@@Z 0x008561A0,
//   ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z 0x00857F30, CCharString::~CCharString 0x0099EAE0.
// Port + respell (agent BEH48, 2026-12-07, run uAC5): was the pointer form ??0CCreatureAction_MidAttackSide@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z over a row-local
//   class; now the PDB reference form on the shared action header: the polymorphic `_PROTOTYPE` class (the header's only one) with the uON4
//   declaration-only `_CTOR` and the new declaration-only `_OVERRIDES` (slots 11 / 12, so the emitted vftable is retail's), defined out of line, as the BEH46 uOC row 0x008BFBE0. The callers already bind this spelling (landing beh47 ruling 2: split_fixable until this port).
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
#define FABLE_RETAIL_CCREATUREACTION_MIDATTACKSIDE_PROTOTYPE
#define FABLE_RETAIL_CCREATUREACTION_MIDATTACKSIDE_CTOR
#define FABLE_RETAIL_CCREATUREACTION_MIDATTACKSIDE_OVERRIDES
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
#include "engine/CCreatureAction_MidAttackSide.h"

CCreatureAction_MidAttackSide::CCreatureAction_MidAttackSide(CThingCreatureBase& creature, CThingCreatureBase& target)
    : CCombatActionBase(creature, target, 150, GetSoundPair(creature, "SWORD_SWING"))
{
}
