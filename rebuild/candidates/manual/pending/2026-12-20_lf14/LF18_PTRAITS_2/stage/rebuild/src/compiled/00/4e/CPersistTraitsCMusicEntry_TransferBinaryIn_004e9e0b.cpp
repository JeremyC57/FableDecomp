// CPersistTraits<NParticleAttachment::CParticleAttachmentInfo>::TransferBinaryIn(CMemoryDataInputStream& stream, CParticleAttachmentInfo& value) -- binary read of one particle attachment: ParticleIndex, the AttachmentObjectName def string through its own reader, GenerationCutoffDistance, then the DummyObject byte as a bool
// Leaf: ?TransferBinaryIn@?$CPersistTraits@VCParticleAttachmentInfo@NParticleAttachment@@@@QAEXAAVCMemoryDataInputStream@@AAVCParticleAttachmentInfo@NParticleAttachment@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E9E0B, 277 bytes, `ret 8` (traits `this` unused).
// Identity: one PDB (FableWin): FableWin.pdb ?TransferBinaryIn@?$CPersistTraits@VCParticleAttachmentInfo@NParticleAttachment@@@@QAEXAAVCMemoryDataInputStream@@
//   AAVCParticleAttachmentInfo@NParticleAttachment@@@Z (0x01C12534; Ego_r keeps only the value-returning overload 0x00463780, ICF-folded with
//   CMusicEntry's: line records tc_particle_attacher.hpp 81-85 and sound_def.hpp 186-190). Kit LF18_PTRAITS_2; HEAD spelled it
//   CPersistTraits<CMusicEntry> (pointer form), shared with the byte-identical twin 0x0046B545 (both elements are long/ulong, CDefString,
//   float, bool: the bytes prove nothing). Basis: the caller chain (EXTRA_RULES "Template-instance twins split by their element run"): the
//   only caller is GFSerialiseVectorBinaryIn<CParticleAttachmentInfo> 0x004E9D71 (call at 0x004E9DFB), the load arm of
//   CPersistContext::TransferVector 0x004E9CBA, which CParticleAttacherDef::Transfer 0x004E9CAA (slot 18 of vftable 0x01242364) calls on
//   this+0x28 = CParticleAttacherDef::ParticlesToAttach (Ego_r vector<NParticleAttachment::CParticleAttachmentInfo>).
// Callees: 0x00993CA0 CDataInputStream::ReadWithSrcChunkOverflow(unsigned char*, long) when the chunk runs out,
//   0x0044FC00 CDefString::TransferBinaryIn(CDataInputStream&) (thiscall on value.AttachmentObjectName).
// Shape: CMemoryDataInputStream::Read inlined through ReadSLONG / ReadFloat / ReadEBOOL (each local homed in the dead stream-argument slot);
//   the bool read as a byte and normalised (`cmp byte [ebp+0Bh],0 ; setne`). EBP frame + size TU (`#pragma optimize("y", off)` + `("s", on)`,
//   after the includes).
// Linkage: a header body in retail (pick-any); this row keeps the landed family form (a strong explicit specialisation of the shared
//   CPersistTraits<T> member, 0x0046BA4B / 0x00466C8E / 0x0067F430), family-wide follow-up.
#include "fable_compiler.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRING_TRANSFER             // CDefString::TransferBinaryIn 0x0044FC00 (declaration)
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CParticleAttacherDef.h"
#pragma optimize("y", off)                       // after the includes (GOTCHAS F519-3)
#pragma optimize("s", on)

template<> void CPersistTraits<NParticleAttachment::CParticleAttachmentInfo>::TransferBinaryIn(CMemoryDataInputStream& stream, NParticleAttachment::CParticleAttachmentInfo& value)
{
    value.ParticleIndex = stream.ReadSLONG();
    value.AttachmentObjectName.TransferBinaryIn(stream);
    value.GenerationCutoffDistance = stream.ReadFloat();
    value.DummyObject = stream.ReadEBOOL();
}
