// CSpecialAbilitiesDrainLifeDataDef::Copy(const CDefClassBase* other) -- copy every member of another CSpecialAbilitiesDrainLifeDataDef
// Leaf: ?Copy@CSpecialAbilitiesDrainLifeDataDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00453AAE.
// Name: slot 19 of the class table 0x012320DC; Ego_r.pdb 0x004FA1CE, FableWin.pdb 0x0193F5A6.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSPECIALABILITIESDRAINLIFEDATADEF_ALLOC
#define FABLE_RETAIL_CSPECIALABILITIESDRAINLIFEDATADEF_DEF_VIRTUALS
#define FABLE_RETAIL_DRAIN_PULSE_PASS29
#include "fable_string.h"
#include "engine/CSpecialAbilitiesDrainLifeDataDef.h"
#pragma optimize("s", on)

void CSpecialAbilitiesDrainLifeDataDef::Copy(const CDefClassBase* other)
{
    const CSpecialAbilitiesDrainLifeDataDef& source = *(const CSpecialAbilitiesDrainLifeDataDef*)other;
    CDefClassBase::operator=(source);
    Damage = source.Damage;
}
