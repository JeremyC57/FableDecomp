// CHeroStatsDef::Copy(const CDefClassBase* other) -- the assignment of the whole definition
// Leaf: ?Copy@CHeroStatsDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0047812D, 5 bytes, thiscall, `jmp` at the end.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Slot 19 of the class table 0x012339DC. Calls: the assignment 0x00478132 (a jump).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CHEROSTATSDEF_VECTORS
#define FABLE_RETAIL_CHEROSTATSDEF_DEF_OVERRIDES
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
#include "engine/CAppearanceModifierScalingDef.h"
#include "engine/CAbilityTrackDef.h"
#include "engine/CHeroStatsDef.h"

void CHeroStatsDef::Copy(const CDefClassBase* other)
{
    *this = static_cast<const CHeroStatsDef&>(*other);
}
