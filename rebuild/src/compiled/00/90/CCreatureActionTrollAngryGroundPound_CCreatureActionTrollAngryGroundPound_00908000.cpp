// CCreatureAction_TrollAngryGroundPound::CCreatureAction_TrollAngryGroundPound(CThingCreatureBase&, CThingCreatureBase&) -- the out-of-line constructor:
//   CCreatureAction_TrollWhackGroundBase(creature, target), the vtable, then SetCombatAnimation("STRIKE_AREA_EFFECT")
// Leaf: ??0CCreatureAction_TrollAngryGroundPound@@QAE@AAVCThingCreatureBase@@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00908000, 95 bytes, thiscall, `ret 8`; vtable 0x0128E23C.
// Name: FableWin.pdb only (one PDB, used as proven; 0x02B41510) ??0CCreatureAction_TrollAngryGroundPound@@QAE@AAVCThingCreatureBase@@0@Z (public, user-declared).
// Callees: ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z 0x00857F30 (through the inline CCreatureAction_TrollWhackGroundBase ctor),
//   CCharString::CCharString(const char*, long) 0x0099EBF0, ?SetCombatAnimation@CCombatActionBase@@QAEXABVCCharString@@@Z 0x008574D0, CCharString::~CCharString 0x0099EAE0.
// Port + respell (agent BEH49, 2026-12-07, run uTG): was the pointer form ??0CCreatureAction_TrollAngryGroundPound@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z over a
//   row-local class; now the PDB reference form on the shared action header (FABLE_RETAIL_CCREATUREACTION_TROLLANGRYGROUNDPOUND_VIRTUAL_MODEL + _CTOR, the
//   declaration-only opt-in of run uON4) defined out of line, the uAC2 form (TrollTunnel 0x00908160). Its emitted vftable's slot 3 is PerformAction 0x008C63A0,
//   ported in this run (vtgate2 with VTG_EXTRA). The callers already bind this spelling (landing beh47 ruling 2: split_fixable until this port).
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
#define FABLE_RETAIL_CCREATUREACTION_TROLLWHACKGROUNDBASE_CLASS
#define FABLE_RETAIL_CCREATUREACTION_TROLLWHACKGROUNDBASE_INLINE_CTOR
#define FABLE_RETAIL_CCREATUREACTION_TROLLANGRYGROUNDPOUND_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_TROLLANGRYGROUNDPOUND_CTOR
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
#include "engine/CCreatureAction_TrollAngryGroundPound.h"

CCreatureAction_TrollAngryGroundPound::CCreatureAction_TrollAngryGroundPound(CThingCreatureBase& creature, CThingCreatureBase& target)
    : CCreatureAction_TrollWhackGroundBase(creature, target)
{
    CCharString name("STRIKE_AREA_EFFECT");
    SetCombatAnimation(name);
}
