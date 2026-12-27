// CHeroDef::Copy(const CDefClassBase* other) -- copy every member of another CHeroDef
// Leaf: ?Copy@CHeroDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0331.
// Name: slot 19 of the class table 0x0123A904; Ego_r.pdb 0x004F9F8F, FableWin.pdb 0x01B9EEB2.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CHERODEF_TYPENAME
#define FABLE_RETAIL_CHERODEF_ALLOC
#define FABLE_RETAIL_CHERODEF_VIRTUAL_MODEL
#include "fable_string.h"
#include "engine/CHeroDef.h"
#pragma optimize("s", on)

void CHeroDef::Copy(const CDefClassBase* other)
{
    const CHeroDef& source = *(const CHeroDef*)other;
    CDefClassBase::operator=(source);
    DefaultTitle = source.DefaultTitle;
    DefaultHeroTrainingStatus = source.DefaultHeroTrainingStatus;
}
