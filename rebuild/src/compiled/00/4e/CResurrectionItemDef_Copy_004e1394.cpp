// CResurrectionItemDef::Copy(const CDefClassBase* other) -- copy every member of another CResurrectionItemDef
// Leaf: ?Copy@CResurrectionItemDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E1394.
// Name: slot 19 of the class table 0x0123D9AC; FableWin.pdb 0x01BBA404 (one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESURRECTIONITEMDEF_ALLOC
#define FABLE_RETAIL_CRESURRECTIONITEMDEF_VIRTUAL_MODEL
#include "fable_string.h"
#include "engine/CResurrectionItemDef.h"
#pragma optimize("s", on)

void CResurrectionItemDef::Copy(const CDefClassBase* other)
{
    const CResurrectionItemDef& source = *(const CResurrectionItemDef*)other;
    CDefClassBase::operator=(source);
    OnUseParticleEffect = source.OnUseParticleEffect;
}
