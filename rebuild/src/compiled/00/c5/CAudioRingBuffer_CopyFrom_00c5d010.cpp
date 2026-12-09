// CSalSwBuffer::MoveFrom -- body as the SDK release build
// Leaf: ?MoveFrom@CSalSwBuffer@@QAEXAAV1@I@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5D010, 141 bytes, thiscall. Vftable slot (no caller: SDK and retail).
// Name: GameCODA 2.10 SDK spelling (SDK 2.10 CODAApi.lib Release SalSwBuffer.obj defines this symbol with byte-identical code); one source (descriptive_names basis one-source:gamecoda-sdk). No PDB set names it.
//   Was the stand-in ?CopyFrom@CAudioRingBuffer@@QAEXPBV1@K@Z (NFB18 slotleaf, PRIORITY nfb6: a cut closed under one name, evidence/CUTS.tsv).
// Model: engine/CSalSwBuffer.h (shared header, add-only opt-in FABLE_RETAIL_CSALSWBUFFER_MOVEFROM).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#define FABLE_RETAIL_CSALSWBUFFER_MOVEFROM
#include <string.h>
#include "engine/CSalSwBuffer.h"

void CSalSwBuffer::MoveFrom(CSalSwBuffer &src,unsigned int nObjects)
{
    const unsigned char *pbSrc = (const unsigned char *)src.m_pvBuffer + src.m_ReadCursor * src.m_cbObjectSize;
    unsigned char *pbDst = (unsigned char *)m_pvBuffer + m_WriteCursor * m_cbObjectSize;
    unsigned int cbSrcStride = src.m_nObjects * m_cbObjectSize;
    unsigned int cbDstStride = m_nObjects * m_cbObjectSize;
    unsigned int cbCopy = m_cbObjectSize * nObjects;
    for (unsigned int nChannel = 0; nChannel < src.m_nChannels; ++nChannel) {
        memcpy(pbDst, pbSrc, cbCopy);
        pbSrc += cbSrcStride;
        pbDst += cbDstStride;
    }
}
