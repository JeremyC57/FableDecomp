// CSalSwBaseVoice::ProcessSilence(unsigned int nSamples) -- write nSamples samples of silence for every channel of the voice into the
//   shared planar 16-bit process buffer at its write cursor, commit them, and restart the sample-rate converter count
// Leaf: ?ProcessSilence@CSalSwBaseVoice@@AAEXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5AF50, 108 bytes (+ int3 padding), thiscall, `ret 4`.
// Name: GameCODA 2.10 SDK symbol (CODAApi.lib Release SalSwBaseVoice.obj, private, NODUPLICATES COMDAT of 108 bytes = retail length;
//   B's 0x00C5B7C0 = SDK Update calls it at +0x278 / +0x291). One source: descriptive_names basis one-source:gamecoda-sdk.
//   Was the stand-in CSoftwareVoice::ClearMix (NFB2 2026-12-08, HELD with the buf wave: R-NFB2-1).
// Model: engine/CSalSwBaseVoice.h (existing opt-ins). m_ProcessBuffer is the private static at 0x0143BF68 (pData +4, objects +8,
//   object size +0xC, write cursor +0x18); the channel count is m_BufferDesc.nChannels (+0x5C); m_uiSrcCount is +0x1EC (six-channel history: FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23, as B's 0x00C5B7C0 and 0x00C5CF90).
// Callee: ?Add@CSalSwBuffer@@QAEXI@Z 0x00C5CF00 (SDK ProcessSilence REL32 +0x59 = retail call 0x00C5AFA8).
// Shape (kept from the landed row): GetWriteBuffer()'s `m_pvBuffer + m_WriteCursor * m_cbObjectSize` gives retail's object-size-then-
//   cursor loads; each channel is an inline /Oi memset (`rep stosd` + `rep stosb`), the next channel GetNumObjects() shorts on.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#include "engine/CSalSwBaseVoice.h"
#include <string.h>

void CSalSwBaseVoice::ProcessSilence(unsigned int nSamples)
{
    short* psData = (short*)m_ProcessBuffer.GetWriteBuffer();
    for (unsigned int nChannel = 0; nChannel < m_BufferDesc.nChannels; ++nChannel) {
        memset(psData, 0, nSamples * sizeof(short));
        psData += m_ProcessBuffer.GetNumObjects();
    }
    m_ProcessBuffer.Add(nSamples);
    m_uiSrcCount = 0;
}
