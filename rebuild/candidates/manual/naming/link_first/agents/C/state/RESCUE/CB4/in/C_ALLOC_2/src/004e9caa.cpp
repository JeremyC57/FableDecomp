// CParticleAttacherDef::Transfer(CPersistContext&) -- persist the def's particle attachments (+0x28) through the context
// Leaf: ?Transfer@CParticleAttacherDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E9CAA, 16 bytes, virtual thiscall, `ret 4`. Class table 0x01242364 slot 18; Ego_r.pdb and FableWin.pdb have the name.
// Callee: TransferVector<NParticleAttachment::CParticleAttachmentInfo> 0x004E9CBA.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPARTICLEATTACHERDEF_VIRTUAL_DECLS
#include "stlport/fable_containers.h"
class CPersistContext { public: template <class T> void TransferVector(std::vector<T, std::allocator<T> >& value); };   // 0x004E9CBA
#include "engine/CParticleAttacherDef.h"

void CParticleAttacherDef::Transfer(CPersistContext& context)
{
    context.TransferVector(ParticlesToAttach);
}
