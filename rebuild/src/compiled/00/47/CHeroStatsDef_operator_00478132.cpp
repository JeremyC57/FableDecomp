// CHeroStatsDef::operator=(const CHeroStatsDef&) -- the assignment, member by member
// Leaf: ??4CHeroStatsDef@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00478132, 507 bytes, thiscall, `ret 4`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Both PDBs mark it compiler-generated. Calls: CParentDefClassBase::operator= 0x00431ED0, vector assignments 0x0047832D, 0x00454886, 0x0045EF2D, 0x0047857D.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CHEROSTATSDEF_VECTORS
#define FABLE_RETAIL_CHEROSTATSDEF_DEF_OVERRIDES
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
#include "engine/CAppearanceModifierScalingDef.h"
#include "engine/CAbilityTrackDef.h"
#include "engine/CHeroStatsDef.h"

namespace {
// Fidelity: scaffolding, not retail: a use makes the compiler write the assignment out. Never called.
void AssignOne(CHeroStatsDef& to, const CHeroStatsDef& from) { to = from; }
}
