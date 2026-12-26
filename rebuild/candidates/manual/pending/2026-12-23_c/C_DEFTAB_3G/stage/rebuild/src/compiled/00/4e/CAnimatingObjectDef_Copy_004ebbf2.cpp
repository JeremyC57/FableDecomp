// CAnimatingObjectDef::Copy(const CDefClassBase* other) -- copy every member of another CAnimatingObjectDef
// Leaf: ?Copy@CAnimatingObjectDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EBBF2.
// Name: slot 19 of the class table 0x0124376C; Ego_r.pdb 0x0050A160, FableWin.pdb 0x01BADD2A.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CANIMATIONSET_ASSIGN_DECL
#define FABLE_RETAIL_CANIMATINGOBJECTDEF_RTTI_DECLS
#define FABLE_RETAIL_CANIMATINGOBJECTDEF_ALLOC
#define FABLE_RETAIL_CANIMATINGOBJECTDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CAnimatingObjectDef.h"
#pragma optimize("s", on)

void CAnimatingObjectDef::Copy(const CDefClassBase* other)
{
    const CAnimatingObjectDef& source = *(const CAnimatingObjectDef*)other;
    CDefClassBase::operator=(source);
    Animation = source.Animation;
}
