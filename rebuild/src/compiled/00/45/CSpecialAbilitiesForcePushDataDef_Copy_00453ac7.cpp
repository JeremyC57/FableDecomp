// CSpecialAbilitiesForcePushDataDef::Copy(const CDefClassBase* other) -- copy every member of another CSpecialAbilitiesForcePushDataDef
// Leaf: ?Copy@CSpecialAbilitiesForcePushDataDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00453AC7.
// Name: slot 19 of the class table 0x01232144; FableWin.pdb 0x0193F6FD (one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CSpecialAbilitiesForcePushDataDef.h"
#pragma optimize("s", on)

void CSpecialAbilitiesForcePushDataDef::Copy(const CDefClassBase* other)
{
    const CSpecialAbilitiesForcePushDataDef& source = *(const CSpecialAbilitiesForcePushDataDef*)other;
    CDefClassBase::operator=(source);
    Damage = source.Damage;
}
