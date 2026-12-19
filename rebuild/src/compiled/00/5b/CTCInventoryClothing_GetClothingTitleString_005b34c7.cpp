// CTCInventoryClothing::GetClothingTitleString -- LF1 link-first respell (group 1)
// Leaf: ?GetClothingTitleString@CTCInventoryClothing@@SIABVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005B34C7
// Name (LF1 link-first, 2026-12-19): Ego_r.pdb + FableWin.pdb public static CTCInventoryClothing getter (GetClothingIconString / DescriptionString / TitleString); Ego_r places the three 6 bytes apart in retail order 0x005B34BB..0x005B34C7.
//   Was the stand-in `AddChildPrimitive`.
// Fidelity: the string object is an anonymous-namespace global of the clothing TU, so the reference keeps HEAD's typed-in address (baked_address, unchanged from HEAD).
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_STRINGS
#include "engine/CTCInventoryClothing.h"
const CCharString& __fastcall CTCInventoryClothing::GetClothingTitleString()
{
    return *reinterpret_cast<const CCharString*>(0x013B8B98);
}
