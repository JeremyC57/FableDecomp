// std::vector<NParticleAttachment::CParticleAttachmentInfo>::operator=(const vector&) -- STLport 4.6 _vector.c: a new block when the source outgrows the capacity, else assignment over the live elements and construction of the rest
// Leaf: ??4?$vector@VCParticleAttachmentInfo@NParticleAttachment@@V?$allocator@VCParticleAttachmentInfo@NParticleAttachment@@@std@@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E29BA, 241 bytes, thiscall, `ret 4`, compiled for size with a frame pointer.
// Identity (proven): its caller is CParticleAttacherDef::Copy 0x004E299B, for ParticlesToAttach (+0x28). The element has 16 bytes (Ego_r.pdb). It had a local vector class.
// Callees: _M_allocate_and_copy 0x004E2AAB, _M_clear 0x004E2AEC.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_COPY_SIZE_FORCEINLINE
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#include "engine/CParticleAttacherDef.h"
#pragma optimize("s", on)
#pragma optimize("y", off)
template std::vector<NParticleAttachment::CParticleAttachmentInfo>& std::vector<NParticleAttachment::CParticleAttachmentInfo>::operator=(const std::vector<NParticleAttachment::CParticleAttachmentInfo>&);
