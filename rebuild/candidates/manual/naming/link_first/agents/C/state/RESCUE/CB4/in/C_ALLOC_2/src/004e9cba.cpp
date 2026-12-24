// CPersistContext::TransferVector<NParticleAttachment::CParticleAttachmentInfo>(std::vector<NParticleAttachment::CParticleAttachmentInfo>& value) -- the binary-only transfer without a key
// Leaf: ??$TransferVector@VCParticleAttachmentInfo@NParticleAttachment@@@CPersistContext@@QAEXAAV?$vector@VCParticleAttachmentInfo@NParticleAttachment@@V?$allocator@VCParticleAttachmentInfo@NParticleAttachment@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E9CBA, 46 bytes. Callees: CheckCRC 0x00404500 with the empty key, GFSerialiseVectorBinaryIn 0x004E9D71 on the load
//   stream in mode 2, else GFSerialiseVectorBinaryOut 0x004E9CE8 on the save stream.
// Name: Ego_r.pdb and FableWin.pdb have TransferVector<CParticleAttachmentInfo> with the key argument; the overload without it is spelled as the landed 0x0046AA63.
#include "fable_compiler.h"
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOR_NAMED_BODY
#include "engine/CPersistContext.h"
#pragma optimize("s", on)
namespace NParticleAttachment { class CParticleAttachmentInfo; }

template <class T> void CPersistContext::TransferVector(std::vector<T, std::allocator<T> >& vec)
{
    CheckCRC("");
    switch (Mode) {
    case MODE_LOAD_BINARY:
        GFSerialiseVectorBinaryIn(*PLoadStream, vec);
        break;
    default:
        GFSerialiseVectorBinaryOut(*PSaveStream, vec);
        break;
    }
}

template void CPersistContext::TransferVector<NParticleAttachment::CParticleAttachmentInfo>(std::vector<NParticleAttachment::CParticleAttachmentInfo, std::allocator<NParticleAttachment::CParticleAttachmentInfo> >& vec);
