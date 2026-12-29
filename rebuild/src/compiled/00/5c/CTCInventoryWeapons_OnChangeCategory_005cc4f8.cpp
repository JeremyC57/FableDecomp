// CTCInventoryWeapons::OnChangeCategory() -- does nothing
// Leaf: ?OnChangeCategory@CTCInventoryWeapons@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005CC4F8, thiscall, `ret`.
// Identity: slot 37 of CTCInventoryWeapons's vtable 0x01253FF4 (defined here: the slot holds this body in 1 vtable(s), all of CTCInventoryWeapons or derived); the Xbox 360 Test PDB virtual order (third source) aligned on 33 TLC-named slots of that vtable puts OnChangeCategory(void) at this slot; Ego_r/FableWin name set: ?OnChangeCategory@CTCInventoryWeapons@@UAEXXZ; `ret` matches the signature.
// Header: engine/CTCInventoryWeapons.h (opt-ins as in the landed row CTCInventoryWeapons_PutWeaponsInSheathes_005c8101.cpp).
// Size mode: 0x005CC4F8 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCINVENTORYWEAPONS_VSLOTS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CVECTORMAP_FORCEINLINE_FIND
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYWEAPONS_METHODS
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCInventoryWeapons.h"
#include "engine/CTCCarrying.h"
void CTCInventoryWeapons::OnChangeCategory()
{
}
