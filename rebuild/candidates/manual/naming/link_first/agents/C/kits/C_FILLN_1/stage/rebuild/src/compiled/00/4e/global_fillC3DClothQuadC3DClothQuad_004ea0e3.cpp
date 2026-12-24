// std::uninitialized_fill_n<NParticleAttachment::CParticleAttachmentInfo*, unsigned int, NParticleAttachment::CParticleAttachmentInfo >(first, n, x) -- copy-construct n elements from x, a null place skipped; returns first + n
// Leaf: ??$uninitialized_fill_n@PAVCParticleAttachmentInfo@NParticleAttachment@@IV12@@std@@YIPAVCParticleAttachmentInfo@NParticleAttachment@@PAV12@IABV12@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EA0E3, 33 bytes, size-optimised /Gr TU (first in ecx, n in edx, `ret 4`).
// Identity: its only caller is std::vector<NParticleAttachment::CParticleAttachmentInfo>::_M_fill_insert 0x004E9FBC, which names this instance.
// Body: the STLport 4.6 template of the shared stlport/fable_containers.h, explicitly instantiated (form of landed 0x00470BCD / 0x00476505).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CParticleAttacherDef.h"
template NParticleAttachment::CParticleAttachmentInfo* std::uninitialized_fill_n<NParticleAttachment::CParticleAttachmentInfo*,unsigned int,NParticleAttachment::CParticleAttachmentInfo >(NParticleAttachment::CParticleAttachmentInfo*, unsigned int, const NParticleAttachment::CParticleAttachmentInfo&);
