// CActionUseDef::operator=(const CActionUseDef&) -- member by member copy, written by the compiler
// Leaf: ??4CActionUseDef@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045389E. Name: FableWin.pdb and Ego_r.pdb.
// Both PDBs flag the function as compiler-generated. It calls CDefClassBase::operator= 0x00431F10. Its caller is CActionUseDef::Copy.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CACTIONUSEDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CACTIONUSEDEF_MEMBER_TYPES
#define FABLE_RETAIL_TUTORIAL_CATEGORIES_PASS26
#define FABLE_RETAIL_CACTIONUSEDEF_TUTORIAL_CATEGORY_PASS33
#define FABLE_RETAIL_CACTIONUSEDEF_NATURAL_PADDING
#include "fable_string.h"
#include "engine/CActionUseDef.h"
namespace {
// Fidelity: scaffolding, not retail. The assignment makes the compiler write its own operator=.
void AssignActionUseDef(CActionUseDef& to, const CActionUseDef& from) { to = from; }
}
