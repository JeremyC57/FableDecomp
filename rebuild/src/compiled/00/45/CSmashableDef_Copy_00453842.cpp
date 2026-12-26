// CSmashableDef::Copy(const CDefClassBase* other) -- copy every member of another CSmashableDef
// Leaf: ?Copy@CSmashableDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00453842.
// Name: slot 19 of the class table 0x01231F7C; Ego_r.pdb 0x00458B1B, FableWin.pdb 0x01934F15.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSMASHABLEDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CSMASHABLEDEF_ALLOC
#define FABLE_RETAIL_CSMASHABLEDEF_CTOR_DECL
#include "engine/CSmashableDef.h"
#pragma optimize("s", on)

void CSmashableDef::Copy(const CDefClassBase* other)
{
    const CSmashableDef& source = *(const CSmashableDef*)other;
    CDefClassBase::operator=(source);
    Smashable = source.Smashable;
    ReplacementObject_Val = source.ReplacementObject_Val;
    SmashParticleEmitter = source.SmashParticleEmitter;
}
