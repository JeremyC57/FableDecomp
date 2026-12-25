// CSummonableCreatureDef::Copy(const CDefClassBase* other) -- copy every member of another CSummonableCreatureDef
// Leaf: ?Copy@CSummonableCreatureDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0CC0.
// Name: slot 19 of the class table 0x0123C3A4; FableWin.pdb 0x01BAEB1C (one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CSummonableCreatureDef.h"
#pragma optimize("s", on)

void CSummonableCreatureDef::Copy(const CDefClassBase* other)
{
    const CSummonableCreatureDef& source = *(const CSummonableCreatureDef*)other;
    CDefClassBase::operator=(source);
    Rank = source.Rank;
    SummonedBrain = source.SummonedBrain;
}
