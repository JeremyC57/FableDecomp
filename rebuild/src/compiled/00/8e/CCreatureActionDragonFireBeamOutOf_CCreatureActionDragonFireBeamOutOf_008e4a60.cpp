// CCreatureAction_DragonFireBeamOutOf::CCreatureAction_DragonFireBeamOutOf(CThingCreatureBase& owner) -- the combat base for the owner with value 250 and the owner's "SWORD_SWING" sound pair
// Leaf: ??0CCreatureAction_DragonFireBeamOutOf@@QAE@AAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008E4A60, 82 bytes (+ int3 padding), thiscall, `ret 4`. Vtable 0x01286EE4.
// Identity: CCreatureAction_DragonFireBeamOutOf::CCreatureAction_DragonFireBeamOutOf(CThingCreatureBase&) -- proven; evidence: it stores vtable 0x01286EE4 whose RTTI is .?AVCCreatureAction_DragonFireBeamOutOf@@ :
//   CCombatActionBase : CCreatureActionBase : CBaseObject : CBaseClass; FableWin.pdb name set holds
//   ??0CCreatureAction_DragonFireBeamOutOf@@QAE@AAVCThingCreatureBase@@@Z; the literal 0x0127AC80 is "SWORD_SWING". Family G046 (8 combat action
//   constructors; the propagated label "CCombatAction_Guildmaster_HealFollowersInto" is right only for 0x009784A0).
// Callees: CCharString::CCharString(const char*, long) 0x0099EBF0, CCombatActionBase::GetSoundPair(const
//   CThingCreatureBase&, const CCharString&) 0x008561A0 (`__fastcall` protected static of FableWin.pdb, CSoundPair returned
//   through a hidden pointer), CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) 0x00858030
//   (FableWin.pdb), CCharString::~CCharString() 0x0099EAE0.
// Shape: the literal converts to a CCharString temporary first and dies after the base call, before the vtable store; no EH
//   frame (built without /GX).
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_DragonFireBeamOutOf.h"
CCreatureAction_DragonFireBeamOutOf::CCreatureAction_DragonFireBeamOutOf(CThingCreatureBase& creature)
    : CCombatActionBase(creature, 250, GetSoundPair(creature, "SWORD_SWING"))
{
}
