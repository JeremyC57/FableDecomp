// COccupiableDef::Copy(const CDefClassBase* other) -- copy every member of another COccupiableDef
// Leaf: ?Copy@COccupiableDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0D33.
// Name: slot 19 of the class table 0x0123C514; FableWin.pdb 0x01BAFAE5 (one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_COCCUPIABLEDEF_VIRTUAL_MODEL
#include "fable_string.h"
#include "engine/COccupiableDef.h"
#pragma optimize("s", on)

void COccupiableDef::Copy(const CDefClassBase* other)
{
    const COccupiableDef& source = *(const COccupiableDef*)other;
    CDefClassBase::operator=(source);
    TypeFlags = source.TypeFlags;
}
