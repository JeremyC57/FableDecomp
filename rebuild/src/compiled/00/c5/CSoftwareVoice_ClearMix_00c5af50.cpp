// CSalSwBaseVoice::ProcessSilence(unsigned int nSamples) -- write nSamples samples of silence for every channel of the voice into the
//   shared planar 16-bit process buffer at its write cursor, commit them, and restart the sample-rate converter count
// Leaf: ?ProcessSilence@CSalSwBaseVoice@@AAEXI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5AF50, 108 bytes (+ int3 padding), thiscall, `ret 4`.
// Name: GameCODA 2.10 SDK symbol (CODAApi.lib Release SalSwBaseVoice.obj, private, NODUPLICATES COMDAT of 108 bytes = retail length;
//   B's 0x00C5B7C0 = SDK Update calls it at +0x278 / +0x291). One source: descriptive_names basis one-source:gamecoda-sdk.
//   Was the stand-in CSoftwareVoice::ClearMix (NFB4 voice0, 2026-12-08: the early-unblock form of ruling R-NFB2-1).
// Model: `this` is engine/CSalSwBaseVoice.h (existing opt-ins; FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23 for the six-channel history,
//   so m_uiSrcCount sits at retail's +0x1EC); the channel count is m_BufferDesc.nChannels (+0x5C).
// Data: the process buffer at 0x0143BF68 is the class's private static CSalSwBaseVoice::m_ProcessBuffer (SDK SalSwBaseVoice.obj, defined
//   by the static rows 0x01224C00 / 0x0122AE50, run stat), read through engine/CSalSwBuffer.h's inline accessors (GetWriteBuffer,
//   GetNumObjects) and committed with Add 0x00C5CF00. (NFB22 flipa, step 03 of the SalSw wave, R-NFB2-2: was the stand-in global g_mixRing.)
// Shape (kept from the landed row): the channel start is `pData + writePos * frameBytes` (frame-bytes-then-cursor loads); each channel
//   is an inline /Oi memset (`rep stosd` + `rep stosb`), the next channel `capacity` shorts on.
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
