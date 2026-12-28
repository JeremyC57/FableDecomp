// CHeroSpecialMovementDef::operator=(const CHeroSpecialMovementDef&) -- member by member copy, written by the compiler
// Leaf: ??4CHeroSpecialMovementDef@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E1367. Name: FableWin.pdb and Ego_r.pdb.
// Both PDBs flag the function as compiler-generated. It calls CDefClassBase::operator= 0x00431F10. Its caller is CHeroSpecialMovementDef::Copy.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CHEROSPECIALMOVEMENTDEF
#define FABLE_RETAIL_CHEROSPECIALMOVEMENTDEF_NATURAL_PADDING
#include "fable_string.h"
#include "engine/CHeroSpecialMovementDef.h"
namespace {
// Fidelity: scaffolding, not retail. The assignment makes the compiler write its own operator=.
void AssignHeroSpecialMovementDef(CHeroSpecialMovementDef& to, const CHeroSpecialMovementDef& from) { to = from; }
}
