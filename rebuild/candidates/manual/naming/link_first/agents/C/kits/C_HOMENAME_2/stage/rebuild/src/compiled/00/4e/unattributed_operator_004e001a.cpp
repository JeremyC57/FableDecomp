// CCreatureNavigationDef::operator=(const CCreatureNavigationDef&) -- member by member copy, written by the compiler
// Leaf: ??4CCreatureNavigationDef@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E001A. Name: FableWin.pdb and Ego_r.pdb.
// Both PDBs flag the function as compiler-generated. It calls CDefClassBase::operator= 0x00431F10. Its caller is CCreatureNavigationDef::Copy.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCREATURENAVIGATIONDEF
#define FABLE_RETAIL_CCREATURENAVIGATIONDEF_SUBDEF_BASE
#define FABLE_RETAIL_CCREATURENAVIGATIONDEF_NATURAL_PADDING
#include "fable_string.h"
#include "engine/CCreatureNavigationDef.h"
namespace {
// Fidelity: scaffolding, not retail. The assignment makes the compiler write its own operator=.
void AssignCreatureNavigationDef(CCreatureNavigationDef& to, const CCreatureNavigationDef& from) { to = from; }
}
