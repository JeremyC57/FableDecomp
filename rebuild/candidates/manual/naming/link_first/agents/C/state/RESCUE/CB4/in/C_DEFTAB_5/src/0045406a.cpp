// CDragonActionHoverDef::Copy(const CDefClassBase* other) -- copy every member of another CDragonActionHoverDef
// Leaf: ?Copy@CDragonActionHoverDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045406A.
// Name: slot 19 of the class table 0x01232814; FableWin.pdb 0x0194E437 (one PDB).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDragonActionHoverDef.h"
#pragma optimize("s", on)

void CDragonActionHoverDef::Copy(const CDefClassBase* other)
{
    const CDragonActionHoverDef& source = *(const CDragonActionHoverDef*)other;
    CDefClassBase::operator=(source);
    WindSpeed = source.WindSpeed;
}
