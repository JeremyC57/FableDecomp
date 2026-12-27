// CCreatureAction_DragonHoverInto::CCreatureAction_DragonHoverInto(CThingCreatureBase& owner) -- the combat-action base for owner with action code 250 and the owner's "SWORD_SWING" sound pair, then this class's vtable
// Leaf: ??0CCreatureAction_DragonHoverInto@@QAE@AAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009534D0, 82 bytes, thiscall, `ret 4`, returns this. Vtable 0x01293BC4.
// Identity (proven): it stores vtable 0x01293BC4 whose RTTI is .?AVCCreatureAction_DragonHoverInto@@; FableWin.pdb ??0CCreatureAction_DragonHoverInto@@QAE@AAVCThingCreatureBase@@@Z
//   (donor 0x02BE0570); only caller CAIStateGroup_JackDragon::IntoHover 0x00951D60.
// Callees: CCharString(const char*, long) 0x0099EBF0, CCombatActionBase::GetSoundPair(const CThingCreatureBase&, const
//   CCharString&) 0x008561A0 (protected static `__fastcall`, Ego_r.pdb ?GetSoundPair@CCombatActionBase@@KI?AVCSoundPair@@...),
//   CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) 0x00858030, ~CCharString 0x0099EAE0.
//   Literal 0x0127AC80 "SWORD_SWING".
// Shape (family K041, representative 0x008C38B0): the landed H030 combat-action constructors (e.g. 0x008CA5A0) with the
//   owner-only base constructor: the literal converts to a CCharString temporary first, the CSoundPair comes back through
//   the hidden pointer, the string dies after the base call, then the vtable store.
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
#include "engine/CCreatureAction_DragonHoverInto.h"
CCreatureAction_DragonHoverInto::CCreatureAction_DragonHoverInto(CThingCreatureBase& creature)
    : CCombatActionBase(creature, 250, GetSoundPair(creature, "SWORD_SWING"))
{
}
