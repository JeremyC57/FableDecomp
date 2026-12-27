// CHeroExperienceDef::Copy(const CDefClassBase* other) -- the assignment of the whole definition
// Leaf: ?Copy@CHeroExperienceDef@@UAEXPBVCDefClassBase@@@Z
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
