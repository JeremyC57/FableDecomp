// CTCHeroRangedAttacks::GetClassTypeName() const -- the name "CTCHeroRangedAttacks"
// Leaf: ?GetClassTypeName@CTCHeroRangedAttacks@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0078AF50, 25 bytes, thiscall, `ret 4`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Slot 22 of the class table 0x0126BAF4. Calls: CCharString(const char*, long) 0x0099EBF0; StatGetClassTypeName is expanded.
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHERORANGEDATTACKS_CLASSTYPENAME
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroRangedAttacks.h"

CCharString CTCHeroRangedAttacks::GetClassTypeName() const
{
    return StatGetClassTypeName();
}
