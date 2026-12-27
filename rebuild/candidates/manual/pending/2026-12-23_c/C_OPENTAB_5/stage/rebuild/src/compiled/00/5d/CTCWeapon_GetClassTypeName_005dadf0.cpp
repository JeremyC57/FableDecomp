// CTCWeapon::GetClassTypeName() const -- the class name as a string
// Leaf: ?GetClassTypeName@CTCWeapon@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005DADF0, 25 bytes, `ret 4`, slot 22 of the class table 0x012554FC. StatGetClassTypeName stands expanded in it.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callee: CCharString::CCharString(const char*, long) 0x0099EBF0.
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

CCharString CTCWeapon::GetClassTypeName() const
{
    return StatGetClassTypeName();
}
