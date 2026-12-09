// CSalSwBaseVoice::Mix(CSalSwBuffer& rBuffer, unsigned int nChannels, bool bReverb) -- slot 24 of the GameCODA software voice vtables: when
//   bReverb, hand the block to the platform's reverb (slot 25 MixReverbInput); mix every channel of the voice's mix buffer into rBuffer
//   (slot 26 MixChannel; the output channel is 0 for a mono output, else the same channel); then remove one 128-object block from rBuffer
// Leaf: ?Mix@CSalSwBaseVoice@@MAEXAAVCSalSwBuffer@@I_N@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5B0F0, 116 bytes, thiscall `ret 0Ch`.
// Name: GameCODA SDK 2.10 symbol (CODAApi.lib Release SalSwBaseVoice.obj defines ?Mix@CSalSwBaseVoice@@MAEXAAVCSalSwBuffer@@I_N@Z, protected
//   virtual). One source: descriptive_names basis one-source:gamecoda-sdk. Body comparison (NFB23 evidence/SDKCMP.txt): the same 48
//   instructions; the SDK COMDAT is 119 bytes, retail 116, because the two virtual calls are disp8 in retail (+0x64 / +0x68, 28-slot
//   native vtable) and disp32 in the SDK (+0x84 / +0x88), which also changes the loop-alignment padding; m_pMixBuffer is +0xD8 (SDK +0xD0).
//   Was the stand-in ?RenderBlock@CSoftwareVoice@@UAEXPAVCAudioRingBuffer@@K_N@Z (NFB23 run swleaf, SalSw wave step 04).
// Identity: slot 24 (+0x60) of the software voice vtables 0x012B5C60 / 0x012B5CD0 / 0x012B5D70 (data references only; the 3D voice 0x012B8AE0 overrides it);
//   no code reference, no binding as a target.
// Model: `this` is engine/CSalSwBaseVoice.h; m_pMixBuffer +0xD8; CSalSwBuffer::GetNumChannels is the +0x10 read, re-read every pass.
// Callees: virtual slot 25 MixReverbInput (0x00C3F580 empty here, 0x00C5CDC0 in the 2D voice) with the platform's reverb pointer
//   (0x0143BC2C -> +0x17C; the global keeps the stand-in spelling this row binds today, ?g_pCodaSystem@@3PAUCCodaSystem@@A, the SDK's
//   g_pSal); virtual slot 26 MixChannel; CSalSwBuffer::Remove 0x00C5CF20.
// Shape: `nChannels == 1 ? 0 : i` is `dec ; neg ; sbb ; and`.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#include "engine/CSalSwBaseVoice.h"

struct CCodaSystem {                                // landed stand-in spelling of the platform object (the SDK's CSalPlatform, g_pSal)
    unsigned char _pad[0x17c];
    CSalReverb*   m_pMixer;                         // +0x17c the reverb the 2D voice's MixReverbInput feeds
};
extern CCodaSystem* g_pCodaSystem;                  // 0x0143BC2C

void CSalSwBaseVoice::Mix(CSalSwBuffer& rBuffer, unsigned int nChannels, bool bReverb)
{
    if (bReverb)
        MixReverbInput(g_pCodaSystem->m_pMixer, rBuffer, nChannels);
    for (unsigned int i = 0; i < m_pMixBuffer->GetNumChannels(); ++i)
        MixChannel(rBuffer, i, nChannels == 1 ? 0 : i);
    rBuffer.Remove(0x80);
}
