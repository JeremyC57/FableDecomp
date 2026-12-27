// CPlayerInventoryDef::GetSizeofClass() -- 0x70
// Leaf: ?GetSizeofClass@CPlayerInventoryDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00459B53, 4 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Slot 20 of the class table 0x01235274.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefString.h"
#include "engine/CParentDefClassBase.h"
#pragma optimize("s", on)   // this module is compiled for size
#include "engine/CPlayerInventoryDef.h"

unsigned long CPlayerInventoryDef::GetSizeofClass()
{
    return sizeof(CPlayerInventoryDef);
}
