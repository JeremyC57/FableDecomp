// CPlayerInventoryDef::operator=(const CPlayerInventoryDef&) -- the memberwise assignment, in the order of the members
// Leaf: ??4CPlayerInventoryDef@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00462E2D, 75 bytes, thiscall, `ret 4`, returns this.
// Name: Ego_r.pdb and FableWin.pdb. Its only reference is the jump of Copy 0x00462E28.
// Callees: CParentDefClassBase::operator= 0x00431ED0, vector<long>::operator= 0x00454886 (three times), vector<bool>::operator= 0x00462E78.
// The class records of Ego_r.pdb and FableWin.pdb mark the assignment compiler-generated: it is not declared, and VC7.1 makes the whole body.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "engine/CDefString.h"
#include "engine/CParentDefClassBase.h"
#pragma optimize("s", on)   // this module is compiled for size
#include "engine/CPlayerInventoryDef.h"

namespace {
void AssignOne(CPlayerInventoryDef& to, const CPlayerInventoryDef& from) { to = from; }
}
