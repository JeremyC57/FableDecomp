// CBoastingPodiumDef::Copy(const CDefClassBase* other) -- copy every member of another CBoastingPodiumDef
// Leaf: ?Copy@CBoastingPodiumDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E0A4E.
// Name: slot 19 of the class table 0x0123BF0C; FableWin.pdb 0x01BAB72C (one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CBoastingPodiumDef.h"
#pragma optimize("s", on)

void CBoastingPodiumDef::Copy(const CDefClassBase* other)
{
    const CBoastingPodiumDef& source = *(const CBoastingPodiumDef*)other;
    CDefClassBase::operator=(source);
    HeroOnPodiumRadius = source.HeroOnPodiumRadius;
}
