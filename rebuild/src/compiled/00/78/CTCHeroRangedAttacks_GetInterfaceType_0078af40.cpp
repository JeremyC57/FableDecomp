// CTCHeroRangedAttacks::GetInterfaceType() const -- the type of the component, 129
// Leaf: ?GetInterfaceType@CTCHeroRangedAttacks@@UBE?AW4ETCInterfaceType@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0078AF40, 6 bytes, thiscall, plain `ret`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Slot 21 of the class table 0x0126BAF4.
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroRangedAttacks.h"

ETCInterfaceType CTCHeroRangedAttacks::GetInterfaceType() const
{
    return TCI_HERO_RANGED_ATTACKS;
}
