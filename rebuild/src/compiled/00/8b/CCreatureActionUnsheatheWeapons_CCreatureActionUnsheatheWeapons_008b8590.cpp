// CCreatureAction_UnsheatheWeapons::CCreatureAction_UnsheatheWeapons(CThingCreatureBase& creature) -- base CCombatActionBase(creature, 0, a zeroed
// CSoundPair), own vtable (0x0127B1B4), WeaponType (+0x114) = UNSHEATHE_ALL_WEAPONS (2)
// Leaf: ??0CCreatureAction_UnsheatheWeapons@@QAE@AAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008B8590, length 64 bytes, `ret 4`.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030.
// Shape: the creature is loaded into edx before the frame; the priority 0 shares the zero register that also builds the sound
// pair (inline constructor, register-zeroed stack stores); the member is stored after the vtable.
// NF39 (2026-11-16): moved off its local CCombatActionBase / CSoundPair / class models (pointer argument) onto the shared
//   engine/CCreatureAction_UnsheatheWeapons.h (opt-in FABLE_RETAIL_CCREATUREACTION_UNSHEATHEWEAPONS, which names 0x008B8590),
//   engine/CCombatActionBase.h (MELEE + SOUNDCTOR: ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@JABVCSoundPair@@@Z 0x00858030),
//   engine/CSoundPair.h and engine/EUnsheatheWeaponType.h (Ego_r.pdb enumerators: 2 = UNSHEATHE_ALL_WEAPONS). Evidence: Ego_r.pdb + FableWin.pdb
//   ??0CCreatureAction_UnsheatheWeapons@@QAE@AAVCThingCreatureBase@@@Z (one reference argument, `ret 4`); the landed callers already bind it.
// Defines: the landed 0x00929340 BanditPlayDice::Update preamble (the class header's chain) + SOUNDCTOR.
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
#define FABLE_RETAIL_CCREATUREACTION_UNSHEATHEWEAPONS
#define FABLE_RETAIL_VT_CCREATUREACTION_UNSHEATHEWEAPONS
#define FABLE_RETAIL_CCREATUREACTION_UNSHEATHEWEAPONS_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/EUnsheatheWeaponType.h"
#include "engine/CCreatureAction_UnsheatheWeapons.h"
CCreatureAction_UnsheatheWeapons::CCreatureAction_UnsheatheWeapons(CThingCreatureBase& creature)
    : CCombatActionBase(creature, 0, CSoundPair())
    , WeaponType(UNSHEATHE_ALL_WEAPONS)
{
}
