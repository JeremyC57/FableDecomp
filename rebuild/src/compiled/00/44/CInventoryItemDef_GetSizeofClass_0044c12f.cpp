// CInventoryItemDef::GetSizeofClass() -- the size of the class
// Leaf: ?GetSizeofClass@CInventoryItemDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0044C12F.
// Name: slot 20 of the class table 0x01231DBC; FableWin.pdb 0x01930AA2 (one PDB).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CLOTHING_DEFS
#define FABLE_RETAIL_CINVENTORYITEMDEF_ALLOC
#define FABLE_RETAIL_CINVENTORYITEMDEF_COPY_DECLS
#define FABLE_RETAIL_CINVENTORYITEMDEF_DEF_OVERRIDES
#include "engine/CInventoryItemDef.h"
#pragma optimize("s", on)

unsigned long CInventoryItemDef::GetSizeofClass()
{
    return sizeof(CInventoryItemDef);
}
