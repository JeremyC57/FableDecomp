// Leaf: ?Transfer@CParticleAttacherDef@@UAEXAAVCPersistContext@@@Z
namespace std { template <class T0, class T1> class vector; }
namespace NParticleAttachment { class CParticleAttachmentInfo; }
namespace std { template <class T0> class allocator; }
class CPersistContext { public:   public: template <class T0> void TransferVector(std::vector<NParticleAttachment::CParticleAttachmentInfo, std::allocator<NParticleAttachment::CParticleAttachmentInfo> >&); public: };
struct CParticleAttacherDef { char pad[0x28 - 4]; virtual void Transfer(CPersistContext& ctx); };   // the vptr takes +0x00
void CParticleAttacherDef::Transfer(CPersistContext& ctx){ ((CPersistContext*)(&ctx))->TransferVector<NParticleAttachment::CParticleAttachmentInfo>(*(std::vector<NParticleAttachment::CParticleAttachmentInfo, std::allocator<NParticleAttachment::CParticleAttachmentInfo> >*)(reinterpret_cast<char*>(this) + 0x28)); }
// Stand-in (owner rule 2026-11-05): the real method on a stand-in class named after the real class (retail ?Transfer@CParticleAttacherDef@@UAEXAAVCPersistContext@@@Z); evidence: RTTI vtable slot + PDB name set.
