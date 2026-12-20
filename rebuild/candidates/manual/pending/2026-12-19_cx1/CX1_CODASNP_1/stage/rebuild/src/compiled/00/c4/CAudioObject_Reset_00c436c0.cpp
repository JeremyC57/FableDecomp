// CCodaSource::SetNotPlaying() -- stop the source: with any low status bits set, uncount its voice unless it sits in an uncounted state
//   (8, 0, 1) and is not mixing, stop a voice the source owns or release it to the SAL context, clear the low 16 status bits and raise
//   the play callback; always zero the play cursor (+0xF0)
// Leaf: ?SetNotPlaying@CCodaSource@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C436C0, 160 bytes, thiscall, plain `ret`.
// Names (CX1 CX1_CODASNP_1): GameCODA 2.10 SDK, one source (descriptive_names line): CODAApi.lib CodaSource.obj
//   ?SetNotPlaying@CCodaSource@@AAEXXZ (nodup, 160 bytes, private: A; 0 non-relocation differences). Was ?Reset@CAudioObject@@QAEXXZ on
//   a row-local model.
// Callees: CSalPlatform::DecPlayingVoices 0x00C3EB00 and CSalContext::ReleaseVoice 0x00C4D070 on CODA.GetSal(), voice slot 11 Stop(0).
// Data: CODA.GetSal() loads ?CODA@@3VCCodaContext@@A + 4 (0x0143BB5C) in place of the alias spelling ?g_pVoiceManager@@3PAVCVoiceManager@@A
//   (0x0143BB5C): spelling and addend change together (DATA_ADDEND.tsv; staged as a replace owner, proven by gate step 7d).
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALCONTEXT_VOICES
#define FABLE_RETAIL_CCODASOURCE_SETNOTPLAYING
#include "engine/CCodaSource.h"
#include "engine/CSalPlatform.h"
#include "engine/CSalVoice.h"

void CCodaSource::SetNotPlaying()
{
    if (m_ffStatus & 0xffff) {
        unsigned int state = m_ffStatus & 0x7f;
        if ((state != 8 && state != 0 && state != 1) || IsMixing())
            CODA.GetSal().DecPlayingVoices(m_pVoice);
        if (m_pVoice) {
            if (IsVoiceOwned())
                m_pVoice->Stop(0);
            else {
                CODA.GetSal().ReleaseVoice(m_pVoice);
                m_pVoice = 0;
            }
        }
        m_ffStatus &= 0xffff0000;
        if (m_pfnPlayCallback)
            m_pfnPlayCallback(this, m_ffStatus & 0xffff, m_PlayCallbackData);
    }
    m_cbPlayCursor = 0;
}
