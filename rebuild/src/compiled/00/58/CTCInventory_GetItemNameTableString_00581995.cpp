// CTCInventory::GetItemNameTableString -- LF1 link-first respell (group 1)
// Leaf: ?GetItemNameTableString@CTCInventory@@SIABVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00581995
// Name (LF1 link-first, 2026-12-19): Ego_r.pdb + FableWin.pdb public static CTCInventory getter (GetItemNameTableString / GetItemIconString / GetItemDescriptionString); Ego_r places the three 6 bytes apart in retail order 0x00581995..0x005819A1.
//   Was the stand-in `AddChildPrimitive`.
// Data: ITEM_NAME_TABLE_STRING 0x013B8B54, an anonymous-namespace CCharString of the same original file; its initializer is the landed row 0x0121A8FB.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORY_ORIGINAL_COMPLETE_CLASS_PASS22
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#include "engine/ETCInterfaceType.h"
#include "engine/CTCInventory.h"
namespace {
extern CCharString ITEM_NAME_TABLE_STRING;    // 0x013B8B54
}

const CCharString& __fastcall CTCInventory::GetItemNameTableString()
{
    return ITEM_NAME_TABLE_STRING;
}
