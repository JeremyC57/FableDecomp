// Leaf: ??$TransferVector@VCParticleAttachmentInfo@NParticleAttachment@@@CPersistContext@@QAEXAAV?$vector@VCParticleAttachmentInfo@NParticleAttachment@@V?$allocator@VCParticleAttachmentInfo@NParticleAttachment@@@std@@@std@@@Z

#pragma optimize("s", on)
#include "fable_compiler.h"
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFER_BINARY_BODY
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "engine/CDataOutputStream.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CPersistContext.h"
#include "engine/CParticleAttacherDef.h"
template void CPersistContext::TransferVector<NParticleAttachment::CParticleAttachmentInfo>(std::vector<NParticleAttachment::CParticleAttachmentInfo, std::allocator<NParticleAttachment::CParticleAttachmentInfo> >& vec);
