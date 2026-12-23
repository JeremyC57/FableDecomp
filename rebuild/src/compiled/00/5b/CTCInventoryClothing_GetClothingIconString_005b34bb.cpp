// CTCInventoryClothing::GetClothingIconString -- LF1 link-first respell (group 1)
// Leaf: ?GetClothingIconString@CTCInventoryClothing@@SIABVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005B34BB
// Name (LF1 link-first, 2026-12-19): Ego_r.pdb + FableWin.pdb public static CTCInventoryClothing getter (GetClothingIconString / DescriptionString / TitleString); Ego_r places the three 6 bytes apart in retail order 0x005B34BB..0x005B34C7.
//   Was the stand-in `AddChildPrimitive`.
// Data: CLOTHING_ICON_STRING 0x013B8BA0, an anonymous-namespace CCharString of the same original file; its initializer is the landed row 0x0121AB05.
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_STRINGS
#include "engine/CTCInventoryClothing.h"
namespace {
extern CCharString CLOTHING_ICON_STRING;    // 0x013B8BA0
}

const CCharString& __fastcall CTCInventoryClothing::GetClothingIconString()
{
    return CLOTHING_ICON_STRING;
}
