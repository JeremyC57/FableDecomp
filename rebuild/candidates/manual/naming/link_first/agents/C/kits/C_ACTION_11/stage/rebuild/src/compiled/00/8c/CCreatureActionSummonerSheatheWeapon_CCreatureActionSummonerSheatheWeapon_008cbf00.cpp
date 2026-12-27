// CCreatureAction_SummonerSheatheWeapon::CCreatureAction_SummonerSheatheWeapon(CThingCreatureBase&) -- the inlined constructor of CCreatureAction_SheatheWeapons (CCombatActionBase(creature, 0, zeroed CSoundPair), PlayedSound at +0x114 cleared; its own table store is dropped) then this class's vtable (0x0128360C)
// Leaf: ??0CCreatureAction_SummonerSheatheWeapon@@QAE@AAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CBF00, length 63 bytes.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030.
// Shape: the byte at +0x114 is stored BEFORE the vtable store, so it belongs to the base CCreatureAction_SheatheWeapons, whose constructor is
// expanded here and whose own table store the compiler drops; the action code 0 is pushed as an immediate and the
// sound pair zeroed with immediate stores (no shared zero register, unlike the register-zeroed 150-code shells). `ret 4`.
// Naming (NF459, r454b): the constructor takes `CThingCreatureBase&`, ??0CCreatureAction_SummonerSheatheWeapon@@QAE@AAVCThingCreatureBase@@@Z as both PDB name sets (Ego_r + FableWin) spell it (was ??0CCreatureAction_SummonerSheatheWeapon@@QAE@PAVCThingCreatureBase@@@Z); a reference passes the same pointer, so the object is unchanged.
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
#define FABLE_RETAIL_VT_CCREATUREACTION_SHEATHEWEAPONS
#define FABLE_RETAIL_CCREATUREACTION_SHEATHEWEAPONS_INLINE_CTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_SummonerSheatheWeapon.h"
CCreatureAction_SummonerSheatheWeapon::CCreatureAction_SummonerSheatheWeapon(CThingCreatureBase& creature)
    : CCreatureAction_SheatheWeapons(creature)
{
}
