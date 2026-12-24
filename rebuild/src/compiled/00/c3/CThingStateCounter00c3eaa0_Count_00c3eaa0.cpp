// CSalPlatform::IncPlayingVoices(const CSalVoice* pVoice) -- one voice started: raise the hardware count (+0x1D0), the software 3D count (+0x1CC) or the software 2D count (+0x1C8)
// Leaf: ?IncPlayingVoices@CSalPlatform@@QAEXPBVCSalVoice@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3EAA0, 84 bytes, thiscall `ret 4`. Only caller: CCodaSource::SetPlayMode 0x00C43570.
// Name: GameCODA SDK 2.10: CCodaSource::SetPlayMode calls ?IncPlayingVoices@CSalPlatform@@QAEXPBVCSalVoice@@@Z at this place (one source, descriptive_names line).
// Counterpart: DecPlayingVoices 0x00C3EB00.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALCONTEXT_VOICES
#define FABLE_RETAIL_CSALPLATFORM_INCPLAYINGVOICES
#include "engine/CCodaObject.h"
#include "engine/CSalVoice.h"
#include "engine/CSalPlatform.h"

void CSalPlatform::IncPlayingVoices(const CSalVoice* pVoice)
{
    if (!pVoice->IsSoftware())
        ++m_nHwVoicesPlaying;
    else if (pVoice->Is3D())
        ++m_nSw3DVoicesPlaying;
    else
        ++m_nSw2DVoicesPlaying;
}
