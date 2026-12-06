// CInventoryItemDef::Alloc() -- the def factory: new CInventoryItemDef (operator new 0x00BFEA1A, 0x70 bytes), then a tail jump to the out-of-line default constructor 0x0044C108 when the block is not null
// Leaf: ?Alloc@CInventoryItemDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0044F644, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CInventoryItemDef@@SIPAVCDefClassBase@@XZ; push 0x70 = sizeof(CInventoryItemDef) (Ego_r.pdb, header assert).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CLOTHING_DEFS
#define FABLE_RETAIL_CINVENTORYITEMDEF_ALLOC
#define FABLE_RETAIL_CINVENTORYITEMDEF_COPY_DECLS
#define FABLE_RETAIL_CINVENTORYITEMDEF_DEF_OVERRIDES
#include "engine/CInventoryItemDef.h"

CDefClassBase* FABLE_FASTCALL CInventoryItemDef::Alloc()
{
    return new CInventoryItemDef;
}
