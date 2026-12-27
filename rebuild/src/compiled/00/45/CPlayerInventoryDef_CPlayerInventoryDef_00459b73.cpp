// CPlayerInventoryDef::~CPlayerInventoryDef() -- free the four vectors, the last one first, then the base
// Leaf: ??1CPlayerInventoryDef@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00459B73, 67 bytes, thiscall.
// Name: Ego_r.pdb and FableWin.pdb. Its only caller is the deleting destructor 0x00459B57.
// Callees: free 0x00BFEA14 (four times), ~CParentDefClassBase 0x00430300 (a jump).
// The class records of Ego_r.pdb and FableWin.pdb mark the destructor compiler-generated: it is not declared, and it stores no class table.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefString.h"
#include "engine/CParentDefClassBase.h"
#pragma optimize("s", on)   // this module is compiled for size
#include "engine/CPlayerInventoryDef.h"

namespace {
void DestroyOne(CPlayerInventoryDef& def) { def.CPlayerInventoryDef::~CPlayerInventoryDef(); }
}
