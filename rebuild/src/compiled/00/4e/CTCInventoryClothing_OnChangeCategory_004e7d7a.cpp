// CTCInventoryClothing::OnChangeCategory() -- does nothing
// Leaf: ?OnChangeCategory@CTCInventoryClothing@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E7D7A, thiscall, `ret`.
// Identity: slot 37 of CTCInventoryClothing's vtable 0x0124356C (defined here: the slot holds this body in 1 vtable(s), all of CTCInventoryClothing or derived); the Xbox 360 Test PDB virtual order (third source) aligned on 35 TLC-named slots of that vtable puts OnChangeCategory(void) at this slot; Ego_r/FableWin name set: ?OnChangeCategory@CTCInventoryClothing@@UAEXXZ; `ret` matches the signature.
// Header: engine/CTCInventoryClothing.h (opt-ins as in the landed row CTCInventoryClothing_ClearClothingMenuEntries_005b432c.cpp).
// Size mode: 0x004E7D7A is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_VSLOTS
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_MENUENTRIES
#include "engine/CTCInventoryClothing.h"
void CTCInventoryClothing::OnChangeCategory()
{
}
