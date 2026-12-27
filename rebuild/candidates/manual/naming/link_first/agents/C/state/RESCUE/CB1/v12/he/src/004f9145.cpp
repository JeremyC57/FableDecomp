// CHeroExperienceDef::Copy(const CDefClassBase* other) -- the assignment of the whole definition
// Leaf: ?Copy@CHeroExperienceDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004F9145, 5 bytes, thiscall, `jmp` at the end.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Slot 19 of the class table 0x0124390C. Calls: the assignment 0x004F914A (a jump).
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CATTACKHISTORYCOMBO
#define FABLE_RETAIL_CHEROEXPERIENCEDEF_TRANSFER
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_CHEROEXPERIENCEDEF_DEF_OVERRIDES
#include "stlport/fable_map.h"
#include "engine/CHeroExperienceDef.h"

void CHeroExperienceDef::Copy(const CDefClassBase* other)
{
    *this = static_cast<const CHeroExperienceDef&>(*other);
}
