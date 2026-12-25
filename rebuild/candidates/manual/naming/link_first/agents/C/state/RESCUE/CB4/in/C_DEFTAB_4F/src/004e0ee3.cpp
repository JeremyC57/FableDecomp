// CTavernTableDef::Copy(const CDefClassBase* other) -- copy every member of another CTavernTableDef
// Leaf: ?Copy@CTavernTableDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0EE3.
// Name: slot 19 of the class table 0x0123C964; Ego_r.pdb 0x004FA10F, FableWin.pdb 0x01BB17E8.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTAVERNTABLEDEF
#define FABLE_RETAIL_CTAVERNTABLEDEF_ALLOC
#include "fable_string.h"
#include "engine/CTavernTableDef.h"
#pragma optimize("s", on)

void CTavernTableDef::Copy(const CDefClassBase* other)
{
    const CTavernTableDef& source = *(const CTavernTableDef*)other;
    CDefClassBase::operator=(source);
    AddTankards = source.AddTankards;
    HighQualityTankards = source.HighQualityTankards;
}
