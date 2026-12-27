// CCreatureAction_UnsheatheWeapons::CCreatureAction_UnsheatheWeapons() -- base CCombatActionBase(150), own vtable (0x0127B1B4), the mode at +0x114 set to 2
// Leaf: ??0CCreatureAction_UnsheatheWeapons@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008B8560, length 48 bytes.
// Callees: CCombatActionBase::CCombatActionBase(long) @ 0x00857E40.
// Shape: the default-constructor shell of the landed 11-body family (0x008C9D20) plus one long member stored after the vtable.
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
CCreatureAction_UnsheatheWeapons::CCreatureAction_UnsheatheWeapons()
    : CCombatActionBase(150)
    , WeaponType(UNSHEATHE_ALL_WEAPONS)
{
}
