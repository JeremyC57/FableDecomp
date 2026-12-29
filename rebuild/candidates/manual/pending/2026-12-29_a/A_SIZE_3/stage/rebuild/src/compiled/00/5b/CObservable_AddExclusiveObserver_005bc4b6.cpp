// CTCInventoryBase::SetSelectedCategoryIndex -- LF1 link-first respell (group 1)
// Leaf: ?SetSelectedCategoryIndex@CTCInventoryBase@NInventory@@QAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BC4B6
// Name (LF1 link-first, 2026-12-19): Ego_r.pdb 0x0061F33C + FableWin.pdb 0x023683C7 ?SetSelectedCategoryIndex@CTCInventoryBase@NInventory@@QAEXJ@Z (`mov [ecx+70h],eax ; ret 4`: SelectedCategoryIndex +0x70), right after the landed getter 0x005BC4B2; engine/NInventory_CTCInventoryBase.h (FABLE_RETAIL_CTCINVENTORYBASE_SELECTEDCATEGORYINDEX) already declares it here.
//   Was the stand-in `Set` (made-up T view).
// Size mode: 0x005BC4B6 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_SELECTEDCATEGORYINDEX
#include "engine/NInventory_CTCInventoryBase.h"
namespace NInventory {
void CTCInventoryBase::SetSelectedCategoryIndex(long index)
{
    SelectedCategoryIndex = index;
}
}
