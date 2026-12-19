// CTCInventory::GetItemDescriptionString -- LF1 link-first respell (group 1)
// Leaf: ?GetItemDescriptionString@CTCInventory@@SIABVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005819A1
// Name (LF1 link-first, 2026-12-19): Ego_r.pdb + FableWin.pdb public static CTCInventory getter (GetItemNameTableString / GetItemIconString / GetItemDescriptionString); Ego_r places the three 6 bytes apart in retail order 0x00581995..0x005819A1.
//   Was the stand-in `AddChildPrimitive`.
// Fidelity: the string object is an anonymous-namespace global of the inventory TU, so the reference keeps HEAD's typed-in address (baked_address, unchanged from HEAD).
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
const CCharString& __fastcall CTCInventory::GetItemDescriptionString()
{
    return *reinterpret_cast<const CCharString*>(0x013B8B50);
}
