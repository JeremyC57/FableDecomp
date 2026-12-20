// GFSerialiseVectorBinaryIn<NParticleAttachment::CParticleAttachmentInfo>(CMemoryDataInputStream& stream, vector<CParticleAttachmentInfo>& vec) -- read the element count, resize the particle attachment vector to it, then read every entry in place through its persist traits
// Leaf: ??$GFSerialiseVectorBinaryIn@VCParticleAttachmentInfo@NParticleAttachment@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@VCParticleAttachmentInfo@NParticleAttachment@@V?$allocator@VCParticleAttachmentInfo@NParticleAttachment@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E9D71, 154 bytes, `ret` (__fastcall: the stream in ecx, the vector in edx).
// Identity: Ego_r.pdb (0x0046550B) and FableWin.pdb (0x01C1242D) name this instance (kit LF18_PTRAITS_2; HEAD spelled it <CMusicEntry> in a
//   local reader-adapter form, shared with 0x0046B4AB). Its only caller is the load arm of CPersistContext::TransferVector 0x004E9CBA (call at
//   0x004E9CDF), which CParticleAttacherDef::Transfer 0x004E9CAA (slot 18 of vftable 0x01242364) calls on this+0x28 =
//   CParticleAttacherDef::ParticlesToAttach (Ego_r vector<NParticleAttachment::CParticleAttachmentInfo>).
// Callees: CDataInputStream::ReadWithSrcChunkOverflow @ 0x00993CA0 (the inlined count read's slow path),
//   vector<CParticleAttachmentInfo>::resize(size_type) @ 0x004E9F20 (STLport's one-argument resize, out of line: it builds the _Tp() temporary
//   itself), CPersistTraits<NParticleAttachment::CParticleAttachmentInfo>::TransferBinaryIn @ 0x004E9E0B (both now bound by their PDB spellings).
// Shape: the shared body of engine/CPersistTraits.h (FABLE_RETAIL_GFSERIALISEVECTORBINARYIN; Ego_r line records lib_serialise_binary.hpp 13-21)
//   with the one-argument resize declared only (FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL): the traits' DefaultVal default-constructed first
//   (FableWin ??0CParticleAttachmentInfo@NParticleAttachment@@QAE@XZ, header opt-in FABLE_RETAIL_CPARTICLEATTACHMENTINFO_CTOR) interleaved with
//   the inline 4-byte count read, `vec.resize(count)`, then `traits.TransferBinaryIn(is, vec[i])`. Size TU with a frame pointer:
//   `optimize("y", off)` + `("s", on)`, after the includes.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_GFSERIALISEVECTORBINARYIN
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#define FABLE_RETAIL_CPARTICLEATTACHMENTINFO_CTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CParticleAttacherDef.h"
#include "engine/CPersistTraits.h"
#pragma optimize("y", off)                       // after the includes (GOTCHAS F519-3)
#pragma optimize("s", on)

template void FABLE_FASTCALL GFSerialiseVectorBinaryIn(CMemoryDataInputStream&,std::vector<NParticleAttachment::CParticleAttachmentInfo>&);
