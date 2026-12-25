// CStockItemDef::GetSizeofClass() -- the size of the class
// Leaf: ?GetSizeofClass@CStockItemDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D4110.
// Name: slot 20 of the class table 0x0123B74C; FableWin.pdb 0x01BA8374 (one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSTOCKITEMDEF
#define FABLE_RETAIL_CSTOCKITEMDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CStockItemDef.h"
#pragma optimize("s", on)

unsigned long CStockItemDef::GetSizeofClass()
{
    return sizeof(CStockItemDef);
}
