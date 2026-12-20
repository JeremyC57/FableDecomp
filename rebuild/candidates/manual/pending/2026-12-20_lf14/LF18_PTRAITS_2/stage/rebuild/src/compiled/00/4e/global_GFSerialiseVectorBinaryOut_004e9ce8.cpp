// GFSerialiseVectorBinaryOut<NParticleAttachment::CParticleAttachmentInfo>(CDataOutputStream& stream, vector<CParticleAttachmentInfo>& value) -- write the element count, then every particle attachment through its persist traits
// Leaf: ??$GFSerialiseVectorBinaryOut@VCParticleAttachmentInfo@NParticleAttachment@@@@YIXAAVCDataOutputStream@@AAV?$vector@VCParticleAttachmentInfo@NParticleAttachment@@V?$allocator@VCParticleAttachmentInfo@NParticleAttachment@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E9CE8, 76 bytes, `ret` (__fastcall: the stream in ecx, the vector in edx).
// Identity: Ego_r.pdb (0x004FB666, tc_register.obj) and FableWin.pdb (0x01C12319) name this instance (kit LF18_PTRAITS_2; HEAD spelled it
//   <CMusicEntry> in a local writer-adapter form, shared with 0x0046B422). Its only caller is the save arm of CPersistContext::TransferVector
//   0x004E9CBA (call at 0x004E9CD5), which CParticleAttacherDef::Transfer 0x004E9CAA (slot 18 of vftable 0x01242364) calls on this+0x28 =
//   CParticleAttacherDef::ParticlesToAttach (Ego_r vector<NParticleAttachment::CParticleAttachmentInfo>); the element writer it calls,
//   0x004E9D34, writes the first field through WriteSLONG (Ego_r long ParticleIndex; the CMusicEntry writer 0x0046B46E uses WriteULONG).
// Callees: CDataOutputStream::WriteSLONG @ 0x00993EB0 (the count),
//   CPersistTraits<NParticleAttachment::CParticleAttachmentInfo>::TransferBinaryOut @ 0x004E9D34 (now bound by its PDB spelling).
// Shape: the generic template of the landed 0x0067E720 (Ego_r line records: lib_serialise_binary.hpp 37-45): the traits object's DefaultVal
//   default-constructed inline (FableWin ??0CParticleAttachmentInfo@NParticleAttachment@@QAE@XZ, header opt-in
//   FABLE_RETAIL_CPARTICLEATTACHMENTINFO_CTOR: ParticleIndex 0 and DummyObject false from the zero register, the CDefString's -1 = `or [ebp-10h],-1`,
//   0.0f = `fldz ; fstp`), `count = value.size()` (`sar 4`), `WriteSLONG(count)`, then `traits.TransferBinaryOut(stream, value[i])`. Size TU
//   with a frame pointer: `optimize("y", off)` + `("s", on)`, after the includes.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS_BINARYOUT_CONSTREF
#define FABLE_RETAIL_CPARTICLEATTACHMENTINFO_CTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CParticleAttacherDef.h"
#pragma optimize("y", off)                       // after the includes (GOTCHAS F519-3)
#pragma optimize("s", on)

template<class T>
void FABLE_FASTCALL GFSerialiseVectorBinaryOut(CDataOutputStream& stream,std::vector<T>& value)
{
    CPersistTraits<T> traits;
    long count=value.size();
    stream.WriteSLONG(count);
    for(long i=0;i<count;++i)
        traits.TransferBinaryOut(stream,value[i]);
}
template void FABLE_FASTCALL GFSerialiseVectorBinaryOut(CDataOutputStream&,std::vector<NParticleAttachment::CParticleAttachmentInfo>&);
