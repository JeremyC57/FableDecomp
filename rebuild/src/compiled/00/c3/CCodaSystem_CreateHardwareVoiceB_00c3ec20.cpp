// CSalPlatform::CreateHw3DVoice() -- slot 5 of the CSalPlatform vftable 0x012B5BC0: ask the hardware layer (m_pHw, +0x1D4) for a new 3D voice
//   (CSalHw slot 5, a virtual tail call)
// Leaf: ?CreateHw3DVoice@CSalPlatform@@MAEPAVCSalVoice@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3EC20, 11 bytes, thiscall: `mov ecx,[ecx+1D4h] ; mov eax,[ecx] ; jmp [eax+14h]`.
// Names (CX1 CX1_CODASALVT_1): GameCODA 2.10 SDK, one source (descriptive_names line): CODAApi.lib SalPlatform.obj
//   ?CreateHw3DVoice@CSalPlatform@@MAEPAVCSalVoice@@XZ (strong / nodup, 11 bytes, 0 differences; protected virtual: M). CSalHw slot 5 is
//   Create3DVoice (retail g_OpenAL slot 5 = 0x00C56860). Was ?CreateHardwareVoiceB@CCodaSystem@@UAEPAVCCodaVoice@@XZ on a row-local model.
#define FABLE_RETAIL_CSALCONTEXT_VTABLE
#define FABLE_RETAIL_CSALHW_VIRTUALS
#define FABLE_RETAIL_CSALOPENAL_CREATE_VOICE
#define FABLE_RETAIL_CCODAOBJECTLIST_API
#include "engine/CSalPlatform.h"
#include "engine/CSalOpenAL.h"

CSalVoice* CSalPlatform::CreateHw3DVoice()
{
    return m_pHw->Create3DVoice();
}
