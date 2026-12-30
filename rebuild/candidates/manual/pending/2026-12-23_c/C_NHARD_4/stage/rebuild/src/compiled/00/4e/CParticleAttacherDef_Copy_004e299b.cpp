// CParticleAttacherDef::Copy(const CDefClassBase* src) -- assign the def base, then the vector ParticlesToAttach
// Leaf: ?Copy@CParticleAttacherDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E299B, thiscall, `ret 4`; slot 19 of the vtable 0x01242364 (CParticleAttacherDef).
// Callees: CDefClassBase::operator= 0x00431F10 (the base part), vector<NParticleAttachment::CParticleAttachmentInfo>::operator= 0x004E29BA (ParticlesToAttach, +0x28).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_CPARTICLEATTACHERDEF_VIRTUAL_DECLS
#include "engine/CParticleAttacherDef.h"

void CParticleAttacherDef::Copy(const CDefClassBase* src)
{
    CDefClassBase::operator=(*src);
    ParticlesToAttach = ((const CParticleAttacherDef*)src)->ParticlesToAttach;
}
