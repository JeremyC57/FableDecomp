// CPlayerInventoryDef::Alloc() -- the factory: a new definition of 0x70 bytes
// Leaf: ?Alloc@CPlayerInventoryDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00462F7D, 22 bytes, static, plain `ret`.
// Name: Ego_r.pdb and FableWin.pdb.
// Callees: operator new 0x00BFEA1A; the constructor 0x00459AF3 (a jump).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefString.h"
#include "engine/CParentDefClassBase.h"
#pragma optimize("s", on)   // this module is compiled for size
#include "engine/CPlayerInventoryDef.h"

CDefClassBase* FABLE_FASTCALL CPlayerInventoryDef::Alloc()
{
    return new CPlayerInventoryDef;
}
