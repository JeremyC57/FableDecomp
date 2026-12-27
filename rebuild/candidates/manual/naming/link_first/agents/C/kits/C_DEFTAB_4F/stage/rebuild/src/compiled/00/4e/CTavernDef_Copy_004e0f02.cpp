// CTavernDef::Copy(const CDefClassBase* other) -- copy every member of another CTavernDef
// Leaf: ?Copy@CTavernDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0F02.
// Name: slot 19 of the class table 0x0123CA8C; Ego_r.pdb 0x00458BAC, FableWin.pdb 0x01BB1EB2.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BED_USE_PASS28
#define FABLE_RETAIL_CTAVERNDEF_ALLOC
#include "fable_string.h"
#include "engine/CTavernDef.h"
#pragma optimize("s", on)

void CTavernDef::Copy(const CDefClassBase* other)
{
    const CTavernDef& source = *(const CTavernDef*)other;
    CDefClassBase::operator=(source);
    BedCost = source.BedCost;
}
