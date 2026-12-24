// CCodaSource::Stop(CREFTIME rtStop) -- stop the voice at the given time and change the play state
// Leaf: ?Stop@CCodaSource@@QAEX_J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C43980, 130 bytes, thiscall `ret 8`. Callers: the C API wrappers 0x00C35C30 and 0x00C35C50.
// Name: GameCODA SDK 2.10, CODAApi.lib CodaSource.obj (one source, descriptive_names line). Its body in the SDK is 117 bytes: the call of SetPlayMode(0) is not in it.
// Callees: slot 11 of CSalVoice, Stop; SetPlayMode 0x00C43570; CSalPlatform::DecPlayingVoices 0x00C3EB00.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALCONTEXT_VOICES
#define FABLE_RETAIL_CCODASOURCE_SETNOTPLAYING
#define FABLE_RETAIL_CCODASOURCE_PLAYBACK
#include "engine/CCodaSource.h"
#include "engine/CSalPlatform.h"
#include "engine/CSalVoice.h"

void CCodaSource::Stop(CREFTIME rtStop)
{
    if (!m_pVoice->Stop(rtStop))
        return;
    unsigned int ffPlayMode = GetPlayMode();
    if (ffPlayMode == 1) {
        SetPlayMode(0);
        return;
    }
    if (ffPlayMode == 8)
        return;
    if (!IsMixing() && ffPlayMode != 0 && ffPlayMode != 0x10)
        CODA.GetSal().DecPlayingVoices(m_pVoice);
    m_ffStatus = (m_ffStatus & ~0x7fu) | 8;
    if (m_pfnPlayCallback)
        m_pfnPlayCallback(this, GetPlayStatus(), m_PlayCallbackData);
}
