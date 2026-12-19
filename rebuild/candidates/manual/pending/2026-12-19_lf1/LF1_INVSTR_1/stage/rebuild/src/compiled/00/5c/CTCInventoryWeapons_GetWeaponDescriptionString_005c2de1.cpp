// CTCInventoryWeapons::GetWeaponDescriptionString -- LF1 link-first respell (group 1)
// Leaf: ?GetWeaponDescriptionString@CTCInventoryWeapons@@SIABVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005C2DE1
// Name (LF1 link-first, 2026-12-19): Ego_r.pdb + FableWin.pdb public static CTCInventoryWeapons getter (GetWeaponDescriptionString / GetWeaponTitleString); Ego_r places the two 6 bytes apart in retail order 0x005C2DE1..0x005C2DE7.
//   Was the stand-in `AddChildPrimitive`.
// Fidelity: the string object is an anonymous-namespace global of the weapons TU, so the reference keeps HEAD's typed-in address (baked_address, unchanged from HEAD).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTCINVENTORYWEAPONS_STRINGS
#include "engine/CTCInventoryWeapons.h"
const CCharString& __fastcall CTCInventoryWeapons::GetWeaponDescriptionString()
{
    return *reinterpret_cast<const CCharString*>(0x013B8BAC);
}
