// CTCInventoryMap::OnChangeCategory() -- ResetPrimitiveHandles()
// Leaf: ?OnChangeCategory@CTCInventoryMap@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005FC610, thiscall.
// Identity: slot 37 of the class's retail RTTI vftable 0x01257A9C; Ego_r.pdb and FableWin.pdb both list the method, and the class tables of both
//   donors hold it at the matching slot. The body has byte-identical twins elsewhere; the slot separates them.
// Callee: CTCInventoryMap::ResetPrimitiveHandles 0x005FC510 (tail jump).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORYMAP_ONCHANGECATEGORY
#include "engine/CTCInventoryMap.h"

void CTCInventoryMap::OnChangeCategory()
{
    ResetPrimitiveHandles();
}
