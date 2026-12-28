// COpinionOfHeroDef::operator=(const COpinionOfHeroDef&) -- member by member copy, written by the compiler
// Leaf: ??4COpinionOfHeroDef@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E066C. Name: FableWin.pdb and Ego_r.pdb.
// Both PDBs flag the function as compiler-generated. It calls CDefClassBase::operator= 0x00431F10. Its caller is COpinionOfHeroDef::Copy.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "fable_string.h"
#include "engine/COpinionOfHeroDef.h"
namespace {
// Fidelity: scaffolding, not retail. The assignment makes the compiler write its own operator=.
void AssignOpinionOfHeroDef(COpinionOfHeroDef& to, const COpinionOfHeroDef& from) { to = from; }
}
