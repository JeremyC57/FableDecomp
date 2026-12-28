// CThingDrainLifeShotDef::operator=(const CThingDrainLifeShotDef&) -- member by member copy, written by the compiler
// Leaf: ??4CThingDrainLifeShotDef@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0F52. Name: FableWin.pdb and Ego_r.pdb.
// Both PDBs flag the function as compiler-generated. It calls CDefClassBase::operator= 0x00431F10. Its caller is CThingDrainLifeShotDef::Copy.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHINGDRAINLIFESHOTDEF_CLASS
#include "fable_string.h"
#include "engine/CThingDrainLifeShotDef.h"
namespace {
// Fidelity: scaffolding, not retail. The assignment makes the compiler write its own operator=.
void AssignThingDrainLifeShotDef(CThingDrainLifeShotDef& to, const CThingDrainLifeShotDef& from) { to = from; }
}
