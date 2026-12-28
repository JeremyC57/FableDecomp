// CExplodingObjectDef::operator=(const CExplodingObjectDef&) -- member by member copy, written by the compiler
// Leaf: ??4CExplodingObjectDef@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E05AD. Name: FableWin.pdb and Ego_r.pdb.
// Both PDBs flag the function as compiler-generated. It calls CDefClassBase::operator= 0x00431F10. Its caller is CExplodingObjectDef::Copy.
#pragma optimize("s", on)
#define FABLE_RETAIL_EXPLODING_OBJECT_DEF
#include "engine/CExplodingObjectDef.h"
namespace {
// Fidelity: scaffolding, not retail. The assignment makes the compiler write its own operator=.
void AssignExplodingObjectDef(CExplodingObjectDef& to, const CExplodingObjectDef& from) { to = from; }
}
