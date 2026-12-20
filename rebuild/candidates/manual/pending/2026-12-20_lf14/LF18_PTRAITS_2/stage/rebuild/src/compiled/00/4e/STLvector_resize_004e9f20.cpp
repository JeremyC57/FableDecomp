// std::vector<NParticleAttachment::CParticleAttachmentInfo>::resize(size_type new_size) -- forward to resize(new_size, value_type()) for the particle attachments
// Leaf: ?resize@?$vector@VCParticleAttachmentInfo@NParticleAttachment@@V?$allocator@VCParticleAttachmentInfo@NParticleAttachment@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E9F20, 39 bytes, thiscall, `ret 4`; size-optimised TU.
// Identity: Ego_r.pdb (0x004651D5) and FableWin.pdb (0x01C1C44F) ?resize@?$vector@VCParticleAttachmentInfo@NParticleAttachment@@V?$allocator@...@std@@@std@@QAEXI@Z
//   (kit LF18_PTRAITS_2; HEAD spelled it vector<CMusicEntry>, shared with the twin 0x0046B65A). Its only caller is
//   GFSerialiseVectorBinaryIn<NParticleAttachment::CParticleAttachmentInfo> 0x004E9D71 (call at 0x004E9DE4), the load arm of
//   CPersistContext::TransferVector 0x004E9CBA on CParticleAttacherDef::ParticlesToAttach (+0x28; CParticleAttacherDef::Transfer 0x004E9CAA,
//   slot 18 of vftable 0x01242364). The callee is the two-argument resize 0x004E9F47 (landed, the same instantiation), so the call now
//   binds its own retail address (HEAD's vector<CMusicEntry> model named the CMusicEntry overload, whose home is 0x0046B681).
// Callees: vector<CParticleAttachmentInfo>::resize(size_type, const value_type&) @ 0x004E9F47.
// Shape: STLport `resize(n) { resize(n, _Tp()); }` out of line (FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_OUTOFLINE), the two-argument overload declared
//   only (FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY); the CParticleAttachmentInfo() temporary from the FableWin user ctor (header opt-in
//   FABLE_RETAIL_CPARTICLEATTACHMENTINFO_CTOR): `and [ebp-10h],0 ; fldz ; or [ebp-0Ch],-1 ; fstp [ebp-8] ; ... mov byte [ebp-4],0`.
// Pragma: `#pragma optimize("y", off)` + `#pragma optimize("s", on)`, after the includes (GOTCHAS F519-3: above them the header inlines
//   ??0CDefString / ??0CParticleAttachmentInfo are emitted as /Os pick-any copies, NEQ at 0x0042D9D0).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPARTICLEATTACHMENTINFO_CTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_OUTOFLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CParticleAttacherDef.h"
#pragma optimize("y", off)                       // after the includes (GOTCHAS F519-3)
#pragma optimize("s", on)

template void std::vector<NParticleAttachment::CParticleAttachmentInfo>::resize(std::vector<NParticleAttachment::CParticleAttachmentInfo>::size_type);
