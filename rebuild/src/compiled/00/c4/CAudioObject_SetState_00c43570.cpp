// CCodaSource::SetPlayMode(unsigned int ffPlayMode) -- change the low seven status bits, count or release the voice and raise the play callback
// Leaf: ?SetPlayMode@CCodaSource@@AAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C43570, 220 bytes, thiscall `ret 4`. Callers: Stop 0x00C43980 and Process 0x00C43A10.
// Name: GameCODA SDK 2.10, CODAApi.lib CodaSource.obj (one source, descriptive_names line); private: 220 bytes in the SDK too, the same four calls in the same order.
// Callees: CSalPlatform::DecPlayingVoices 0x00C3EB00, CSalPlatform::IncPlayingVoices 0x00C3EAA0, CSalContext::ReleaseVoice 0x00C4D070, all on CODA.GetSal().
#define FABLE_RETAIL_CSALPLATFORM_INCPLAYINGVOICES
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

void CCodaSource::SetPlayMode(unsigned int ffPlayMode)
{
    ffPlayMode &= 0x7f;
    unsigned int ffOld = GetPlayMode();
    if (ffPlayMode == ffOld)
        return;
    if (!IsMixing()) {
        switch (ffPlayMode) {
        case 0:
            if (ffOld != 8 && ffOld != 1 && ffOld != 0x10)
                CODA.GetSal().DecPlayingVoices(m_pVoice);
            if (!IsVoiceOwned()) {
                CODA.GetSal().ReleaseVoice(m_pVoice);
                m_pVoice = 0;
            }
            break;
        case 2:
            CODA.GetSal().IncPlayingVoices(m_pVoice);
            break;
        case 8:
            if (ffOld != 0 && ffOld != 1 && ffOld != 0x10)
                CODA.GetSal().DecPlayingVoices(m_pVoice);
            break;
        }
    }
    m_ffStatus = (m_ffStatus & ~0x7fu) | ffPlayMode;
    if (ffPlayMode == 0)
        m_ffStatus &= ~0x100u;
    if (m_pfnPlayCallback)
        m_pfnPlayCallback(this, GetPlayStatus(), m_PlayCallbackData);
}
