// CAbilityDef::Copy(const CDefClassBase* other) -- copy every member of another CAbilityDef
// Leaf: ?Copy@CAbilityDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004540D3.
// Name: slot 19 of the class table 0x012328E4; FableWin.pdb 0x0194EA99 (one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CAbilityDef.h"
#pragma optimize("s", on)

void CAbilityDef::Copy(const CDefClassBase* other)
{
    const CAbilityDef& source = *(const CAbilityDef*)other;
    CDefClassBase::operator=(source);
    Ability = source.Ability;
}
