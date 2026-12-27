// CCreatureAction_DragonStrafeOutOf::CCreatureAction_DragonStrafeOutOf(CThingCreatureBase& owner) -- the combat-action base for owner with action code 250 and the owner's "SWORD_SWING" sound pair, then this class's vtable
// Leaf: ??0CCreatureAction_DragonStrafeOutOf@@QAE@AAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008E4AD0, 82 bytes, thiscall, `ret 4`, returns this. Vtable 0x0128702C.
// Identity (proven): it stores vtable 0x0128702C whose RTTI is .?AVCCreatureAction_DragonStrafeOutOf@@; FableWin.pdb ??0CCreatureAction_DragonStrafeOutOf@@QAE@AAVCThingCreatureBase@@@Z
//   (donor 0x02868D60); only caller NCreatureMode::CModeDragonStrafe::FrameUpdate 0x008E07F0 (landed).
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
#define FABLE_RETAIL_CCREATUREACTION_DRAGONSTRAFEOUTOF_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_DRAGONSTRAFEOUTOF_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_DragonStrafeOutOf.h"
CCreatureAction_DragonStrafeOutOf::CCreatureAction_DragonStrafeOutOf(CThingCreatureBase& creature)
    : CCombatActionBase(creature, 250, GetSoundPair(creature, "SWORD_SWING"))
{
}
