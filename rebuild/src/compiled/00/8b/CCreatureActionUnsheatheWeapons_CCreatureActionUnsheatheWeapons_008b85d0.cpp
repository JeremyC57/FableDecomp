// CCreatureAction_UnsheatheWeapons::CCreatureAction_UnsheatheWeapons(CThingCreatureBase&, EUnsheatheWeaponType) -- base CCombatActionBase(owner, 150, zeroed CSoundPair), own vtable (0x0127B1B4), the mode at +0x114 from the argument
// Leaf: ??0CCreatureAction_UnsheatheWeapons@@QAE@AAVCThingCreatureBase@@W4EUnsheatheWeaponType@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008B85D0, length 63 bytes.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030.
// Naming (PLAN5 agent A, C7): Ego_r.pdb + FableWin.pdb ??0CCreatureAction_UnsheatheWeapons@@QAE@AAVCThingCreatureBase@@W4EUnsheatheWeaponType@@@Z
// (creature by reference, the weapon type as the enum; the base ctor takes the creature by reference too); was PAV + long. Its binder
// 0x006EBDD0 is respelled in the same kit.
// Shape: the sound pair is zeroed by its inline constructor (register-zeroed stack stores); the long argument is read from its
// slot after the base call and stored after the vtable (as Level in the landed 0x008CE2F0). `ret 8`: two arguments.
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
CCreatureAction_UnsheatheWeapons::CCreatureAction_UnsheatheWeapons(CThingCreatureBase& creature, EUnsheatheWeaponType weapon_type)
    : CCombatActionBase(creature, 150, CSoundPair())
    , WeaponType(weapon_type)
{
}
