// CTCInventoryStats::OnChangeCategory() -- does nothing
// Leaf: ?OnChangeCategory@CTCInventoryStats@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005D87A1, thiscall, `ret`.
// Identity: slot 37 of CTCInventoryStats's vtable 0x01254ADC (defined here: the slot holds this body in 1 vtable(s), all of CTCInventoryStats or derived); the Xbox 360 Test PDB virtual order (third source) aligned on 34 TLC-named slots of that vtable puts OnChangeCategory(void) at this slot; Ego_r/FableWin name set: ?OnChangeCategory@CTCInventoryStats@@UAEXXZ; `ret` matches the signature.
// Header: engine/CTCInventoryStats.h (opt-ins as in the landed row CTCQuickAccessMenu_ConstructItemCategoryList_00626e40.cpp).
// Size mode: 0x005D87A1 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTCBASE
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CTCBase.h"
#include "engine/CThing.h"
#include "engine/CTCTargetingBase.h"
#include "engine/NUISystem_CList.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CDeletion.h"
#include "engine/CTCInventoryStats.h"
#include "engine/CTCQuickAccessMenu.h"
void CTCInventoryStats::OnChangeCategory()
{
}
