// std::vector<NParticleAttachment::CParticleAttachmentInfo>::_M_clear() -- STLport 4.6: destroy the elements (none has a destructor) and free the block
// Leaf: ?_M_clear@?$vector@VCParticleAttachmentInfo@NParticleAttachment@@V?$allocator@VCParticleAttachmentInfo@NParticleAttachment@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E2AEC, 14 bytes, thiscall, compiled for size.
// Identity (proven): its only caller is the vector's operator= 0x004E29BA (CParticleAttacherDef::ParticlesToAttach). It had a local owner class.
// Callee: free 0x00BFEA14.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#include "engine/CParticleAttacherDef.h"
#pragma optimize("s", on)
template void std::vector<NParticleAttachment::CParticleAttachmentInfo>::_M_clear();
