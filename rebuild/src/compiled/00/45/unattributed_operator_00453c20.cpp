// CContextSensitiveItemDef::operator=(const CContextSensitiveItemDef&) -- member by member copy, written by the compiler
// Leaf: ??4CContextSensitiveItemDef@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00453C20. Name: FableWin.pdb and Ego_r.pdb.
// Both PDBs flag the function as compiler-generated. It calls CDefClassBase::operator= 0x00431F10. Its caller is CContextSensitiveItemDef::Copy.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCONTEXTSENSITIVEITEMDEF_CLASS
#include "engine/CContextSensitiveItemDef.h"
namespace {
// Fidelity: scaffolding, not retail. The assignment makes the compiler write its own operator=.
void AssignContextSensitiveItemDef(CContextSensitiveItemDef& to, const CContextSensitiveItemDef& from) { to = from; }
}
