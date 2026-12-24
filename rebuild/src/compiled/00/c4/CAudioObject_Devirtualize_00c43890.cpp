// CCodaSource::SetPreMixCallback(pfnCallback) -- set the function that sees the data before the mix; a source that only mixed stops doing so
// Leaf: ?SetPreMixCallback@CCodaSource@@QAEXP6GXPAXPBU_CBUFFERDESC@@H@Z@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C43890, 93 bytes, thiscall `ret 4`. Only caller: the call at 0x00C35C19 (no row yet).
// Name: GameCODA SDK 2.10, CODAApi.lib CodaSource.obj (one source, descriptive_names line). The SDK expands SetMixing(false) here, and so does Fable.exe.
// Callee: CSalPlatform::DecPlayingVoices 0x00C3EB00. Member m_pfnPreMixCallback +0xEC.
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

void CCodaSource::SetPreMixCallback(void (FABLE_STDCALL *pfnCallback)(void*, const _CBUFFERDESC*, int))
{
    m_pfnPreMixCallback = pfnCallback;
    if (IsMixing()) {
        m_ffStatus &= ~0x200;
        unsigned int ffPlayMode = GetPlayMode();
        if (ffPlayMode == 0 || ffPlayMode == 8)
            CODA.GetSal().DecPlayingVoices(m_pVoice);
        if (m_pfnPlayCallback)
            m_pfnPlayCallback(this, GetPlayStatus(), m_PlayCallbackData);
    }
}
