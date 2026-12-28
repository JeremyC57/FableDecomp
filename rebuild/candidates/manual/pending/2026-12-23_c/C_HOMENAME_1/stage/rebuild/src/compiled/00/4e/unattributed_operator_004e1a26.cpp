// CLightningOrbDef::operator=(const CLightningOrbDef&) -- member by member copy, written by the compiler
// Leaf: ??4CLightningOrbDef@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E1A26. Name: FableWin.pdb and Ego_r.pdb.
// Both PDBs flag the function as compiler-generated. It calls CDefClassBase::operator= 0x00431F10. Its caller is CLightningOrbDef::Copy.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CLightningOrbDef.h"
namespace {
// Fidelity: scaffolding, not retail. The assignment makes the compiler write its own operator=.
void AssignLightningOrbDef(CLightningOrbDef& to, const CLightningOrbDef& from) { to = from; }
}
