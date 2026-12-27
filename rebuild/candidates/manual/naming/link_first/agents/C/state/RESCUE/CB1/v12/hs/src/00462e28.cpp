// CPlayerInventoryDef::Copy(const CDefClassBase*) -- assign the other definition: a jump to the assignment 0x00462E2D
// Leaf: ?Copy@CPlayerInventoryDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00462E28, 5 bytes.
// Name: Ego_r.pdb and FableWin.pdb. Slot 19 of the class table 0x01235274.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "engine/CDefString.h"
#include "engine/CParentDefClassBase.h"
#pragma optimize("s", on)   // this module is compiled for size
#include "engine/CPlayerInventoryDef.h"

void CPlayerInventoryDef::Copy(const CDefClassBase* other)
{
    *this = static_cast<const CPlayerInventoryDef&>(*other);
}
