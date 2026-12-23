// CTCInventoryClothing::GetClothingDescriptionString -- LF1 link-first respell (group 1)
// Leaf: ?GetClothingDescriptionString@CTCInventoryClothing@@SIABVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005B34C1
// Name (LF1 link-first, 2026-12-19): Ego_r.pdb + FableWin.pdb public static CTCInventoryClothing getter (GetClothingIconString / DescriptionString / TitleString); Ego_r places the three 6 bytes apart in retail order 0x005B34BB..0x005B34C7.
//   Was the stand-in `AddChildPrimitive`.
// Data: CLOTHING_DESC_STRING 0x013B8B9C, an anonymous-namespace CCharString of the same original file; its initializer is the landed row 0x0121AAE8.
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_STRINGS
#include "engine/CTCInventoryClothing.h"
namespace {
extern CCharString CLOTHING_DESC_STRING;    // 0x013B8B9C
}

const CCharString& __fastcall CTCInventoryClothing::GetClothingDescriptionString()
{
    return CLOTHING_DESC_STRING;
}
