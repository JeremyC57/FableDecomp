// CCodaSource::SetMultiFuncEnvelope(const _CMULTIFUNCENVELOPE* pMultiFuncEnv) -- set, change or remove the multi function envelope
// Leaf: ?SetMultiFuncEnvelope@CCodaSource@@QAEXPBU_CMULTIFUNCENVELOPE@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C430E0, 189 bytes, thiscall `ret 4`. Only caller: the call at 0x00C35B59 (no row yet).
// Name: GameCODA SDK 2.10, CODAApi.lib CodaSource.obj (one source, descriptive_names line): 189 bytes in the SDK too.
// Shape: three cases: no record turns the pointer off, the first record is copied into the source and the pointer set, a later one is copied when a field differs. The comparison tests the first field twice and leaves out fDecay.
#define FABLE_RETAIL_CCODASOURCE_PLAYBACK
#include "engine/CCodaSource.h"

void CCodaSource::SetMultiFuncEnvelope(const _CMULTIFUNCENVELOPE* pMultiFuncEnv)
{
    if (!pMultiFuncEnv) {
        if (m_Params.pMultiEnv) {
            m_Params.pMultiEnv = 0;
            m_Params.ffUpdate |= 0x10;
        }
        return;
    }
    if (!m_Params.pMultiEnv) {
        m_Params.pMultiEnv = &m_MultiFuncEnv;
        m_MultiFuncEnv = *pMultiFuncEnv;
        m_Params.ffUpdate |= 0x10;
        return;
    }
    if (m_Params.pMultiEnv->fDelay != pMultiFuncEnv->fDelay || m_Params.pMultiEnv->fAttack != pMultiFuncEnv->fAttack || m_Params.pMultiEnv->fHold != pMultiFuncEnv->fHold || m_Params.pMultiEnv->fDelay != pMultiFuncEnv->fDelay || m_Params.pMultiEnv->fSustain != pMultiFuncEnv->fSustain || m_Params.pMultiEnv->fRelease != pMultiFuncEnv->fRelease || m_Params.pMultiEnv->fPitchScale != pMultiFuncEnv->fPitchScale || m_Params.pMultiEnv->fFilterCutOff != pMultiFuncEnv->fFilterCutOff) {
        *m_Params.pMultiEnv = *pMultiFuncEnv;
        m_Params.ffUpdate |= 0x10;
    }
}
