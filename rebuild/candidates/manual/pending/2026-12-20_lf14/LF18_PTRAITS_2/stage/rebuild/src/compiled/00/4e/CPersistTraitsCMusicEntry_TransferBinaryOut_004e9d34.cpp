// CPersistTraits<NParticleAttachment::CParticleAttachmentInfo>::TransferBinaryOut(CDataOutputStream& stream, const CParticleAttachmentInfo& value) -- write ParticleIndex, the AttachmentObjectName index, GenerationCutoffDistance and DummyObject
// Leaf: ?TransferBinaryOut@?$CPersistTraits@VCParticleAttachmentInfo@NParticleAttachment@@@@QAEXAAVCDataOutputStream@@ABVCParticleAttachmentInfo@NParticleAttachment@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E9D34, 61 bytes, `ret 8` (the empty traits `this` is unused).
// Identity: Ego_r.pdb (0x004FB62A, tc_register.obj) and FableWin.pdb (0x01C123D3) name this instance (kit LF18_PTRAITS_2; HEAD spelled it
//   CPersistTraits<CMusicEntry>, shared with 0x0046B46E). Basis: the element run and the caller chain (EXTRA_RULES "Template-instance twins
//   split by their element run"): the only caller is GFSerialiseVectorBinaryOut<CParticleAttachmentInfo> 0x004E9CE8 (call at 0x004E9D24), the
//   save arm of CPersistContext::TransferVector 0x004E9CBA, which CParticleAttacherDef::Transfer 0x004E9CAA (slot 18 of vftable 0x01242364) calls
//   on this+0x28 = CParticleAttacherDef::ParticlesToAttach (Ego_r vector<NParticleAttachment::CParticleAttachmentInfo>). The bytes agree: the
//   first field goes through WriteSLONG 0x00993EB0 (Ego_r long ParticleIndex), where the CMusicEntry writer 0x0046B46E calls WriteULONG
//   0x00993EA0 (Ego_r unsigned long CMusicEntry::ID).
// Callees: CDataOutputStream::WriteSLONG @ 0x00993EB0 (ParticleIndex; AttachmentObjectName through the inline CDefString::TransferBinaryOut,
//   Ego_r/FableWin ?TransferBinaryOut@CDefString@@QBEXAAVCDataOutputStream@@@Z), WriteFloat @ 0x00993EE0, WriteEBOOL @ 0x00993E30.
// Linkage: Ego_r's line records put the body in tc_particle_attacher.hpp (lines 89-94), a header body (pick-any in retail); this row keeps the
//   landed family form (a strong explicit specialisation of the shared CPersistTraits<T> member, 0x0046AAF0 / 0x004E959D), family-wide follow-up.
// Size-optimised TU: #pragma optimize("s", on) after the includes (the `push dword ptr [esi+N]` argument form).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER           // engine/CDefString.h: the inline CDefString::TransferBinaryOut (WriteSLONG(TablePos))
#define FABLE_RETAIL_CDEFSTRING_TRANSFER             // CDefString::TransferBinaryIn, which the CCREATUREDEF_TRANSFER traits block of engine/CPersistTraits.h names
#define FABLE_RETAIL_CPERSISTTRAITS_BINARYOUT_CONSTREF
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CParticleAttacherDef.h"
#pragma optimize("s", on)                         // after the includes (GOTCHAS F519-3)

template<> void CPersistTraits<NParticleAttachment::CParticleAttachmentInfo>::TransferBinaryOut(CDataOutputStream& stream, const NParticleAttachment::CParticleAttachmentInfo& value)
{
    stream.WriteSLONG(value.ParticleIndex);
    value.AttachmentObjectName.TransferBinaryOut(stream);
    stream.WriteFloat(value.GenerationCutoffDistance);
    stream.WriteEBOOL(value.DummyObject);
}
