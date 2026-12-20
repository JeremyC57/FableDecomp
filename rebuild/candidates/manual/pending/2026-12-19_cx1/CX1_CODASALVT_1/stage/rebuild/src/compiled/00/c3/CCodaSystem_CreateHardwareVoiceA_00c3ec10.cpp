// CSalPlatform::CreateHw2DVoice() -- slot 4 of the CSalPlatform vftable 0x012B5BC0: ask the hardware layer (m_pHw, +0x1D4) for a new 2D voice
//   (CSalHw slot 4, a virtual tail call)
// Leaf: ?CreateHw2DVoice@CSalPlatform@@MAEPAVCSalVoice@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3EC10, 11 bytes, thiscall: `mov ecx,[ecx+1D4h] ; mov eax,[ecx] ; jmp [eax+10h]`, then 5 int3.
// Names (CX1 CX1_CODASALVT_1): GameCODA 2.10 SDK, one source (descriptive_names line): CODAApi.lib SalPlatform.obj
//   ?CreateHw2DVoice@CSalPlatform@@MAEPAVCSalVoice@@XZ (strong / nodup, 11 bytes, 0 differences; protected virtual: M). CSalHw slot 4 is
//   Create2DVoice (SDK CodeView order; retail m_pHw is the OpenAL layer g_OpenAL, vftable 0x012B8C18 slot 4 = 0x00C56CD0). Was
//   ?CreateHardwareVoiceA@CCodaSystem@@UAEPAVCCodaVoice@@XZ on a row-local model.
#define FABLE_RETAIL_CSALCONTEXT_VTABLE
#define FABLE_RETAIL_CSALHW_VIRTUALS
#define FABLE_RETAIL_CSALOPENAL_CREATE_VOICE
#define FABLE_RETAIL_CCODAOBJECTLIST_API
#include "engine/CSalPlatform.h"
#include "engine/CSalOpenAL.h"

CSalVoice* CSalPlatform::CreateHw2DVoice()
{
    return m_pHw->Create2DVoice();
}
