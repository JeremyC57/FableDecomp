// CSalSwBaseVoice::ConvertSampleRate(CSalSwBuffer& rcDest, CSalSwBuffer& rcSource, unsigned int nSamples, unsigned int nChannel) -- linear
//   interpolation of nSamples 16-bit samples from the source buffer's read position into one channel of the planar destination at its
//   write position, stepping the 20.12 fixed-point source count by the source rate; the whole source samples used are then removed
// Leaf: ?ConvertSampleRate@CSalSwBaseVoice@@AAEXAAVCSalSwBuffer@@0II@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5B030, thiscall `ret 0x10`; the one caller is ProcessSamples 0x00C5B480 (m_ProcessBuffer, m_FormatBuffer).
// Name: GameCODA SDK 2.10 symbol (CODAApi.lib Release SalSwBaseVoice.obj defines ?ConvertSampleRate@CSalSwBaseVoice@@AAEXAAVCSalSwBuffer@@0II@Z,
//   private, called by the SDK ProcessSamples). One source: descriptive_names basis one-source:gamecoda-sdk. Was the stand-in
//   ?Resample@CSoftwareVoice@@QAEXPAVCAudioRingBuffer@@0KK@Z (NFB22, SalSw wave, cut min(00c5b030) = {00c5b030, 00c5b480}).
// Model: `this` is engine/CSalSwBaseVoice.h (FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23 for the six-channel history): m_uiSrcRate +0x1E8,
//   m_uiSrcCount +0x1EC; the buffers through engine/CSalSwBuffer.h's inline accessors and Remove 0x00C5CF20.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#include "engine/CSalSwBaseVoice.h"

void CSalSwBaseVoice::ConvertSampleRate(CSalSwBuffer& rcDest, CSalSwBuffer& rcSource, unsigned int nSamples, unsigned int nChannel)
{
    short* dst = (short*)((unsigned char*)rcDest.GetWriteBuffer() + rcDest.GetNumObjects() * nChannel * 2);
    unsigned int pos = m_uiSrcCount;
    short* src = (short*)rcSource.GetReadBuffer();
    for (unsigned int i = 0; i < nSamples; ++i) {
        unsigned int frac = pos & 0xfff;
        unsigned int index = pos >> 12;
        pos += m_uiSrcRate;
        dst[i] = (short)((src[index] * (0x1000 - frac) + src[index + 1] * frac) >> 12);
    }
    m_uiSrcCount = pos & 0xfff;
    rcSource.Remove(pos >> 12);
}
