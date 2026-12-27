// CTCWeapon::GetInterfaceType() const -- TCI_WEAPON (72)
// Leaf: ?GetInterfaceType@CTCWeapon@@UBE?AW4ETCInterfaceType@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005DADE0, 6 bytes, slot 21 of the class table 0x012554FC.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCWEAPON_MEMBERS
#define FABLE_RETAIL_CTCWEAPON_ONCREATE
#define FABLE_RETAIL_CTCWEAPON_VSLOTS
#define FABLE_RETAIL_CTCWEAPON_VSLOTS3
#define FABLE_RETAIL_CTCWEAPON_LIFETIME
#include "fable_string.h"
#include "engine/CTCWeapon.h"

ETCInterfaceType CTCWeapon::GetInterfaceType() const
{
    return TCI_WEAPON;
}
