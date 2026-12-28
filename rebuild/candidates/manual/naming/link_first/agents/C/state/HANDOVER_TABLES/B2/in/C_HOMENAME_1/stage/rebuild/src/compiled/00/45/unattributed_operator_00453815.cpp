// CCarrySlotDef::operator=(const CCarrySlotDef&) -- member by member copy, written by the compiler
// Leaf: ??4CCarrySlotDef@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00453815. Name: FableWin.pdb and Ego_r.pdb.
// Both PDBs flag the function as compiler-generated. It calls CDefClassBase::operator= 0x00431F10. Its caller is CCarrySlotDef::Copy.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "fable_string.h"
#include "engine/CCarrySlotDef.h"
namespace {
// Fidelity: scaffolding, not retail. The assignment makes the compiler write its own operator=.
void AssignCarrySlotDef(CCarrySlotDef& to, const CCarrySlotDef& from) { to = from; }
}
