// CCodaSource::SetPitchLFO(const _CPITCHLFO* pPitchLFO) -- set, change or remove the pitch oscillator
// Leaf: ?SetPitchLFO@CCodaSource@@QAEXPBU_CPITCHLFO@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C431A0, 138 bytes, thiscall `ret 4`. Only caller: the call at 0x00C35B79 (no row yet).
// Name: GameCODA SDK 2.10, CODAApi.lib CodaSource.obj (one source, descriptive_names line): 138 bytes in the SDK too.
// Shape: three cases: no record turns the pointer off, the first record is copied into the source and the pointer set, a later one is copied when a field differs.
#define FABLE_RETAIL_CCODASOURCE_PLAYBACK
#include "engine/CCodaSource.h"

void CCodaSource::SetPitchLFO(const _CPITCHLFO* pPitchLFO)
{
    if (!pPitchLFO) {
        if (m_Params.pPitchLFO) {
            m_Params.pPitchLFO = 0;
            m_Params.ffUpdate |= 0x20;
        }
        return;
    }
    if (!m_Params.pPitchLFO) {
        m_Params.pPitchLFO = &m_PitchLFO;
        m_PitchLFO = *pPitchLFO;
        m_Params.ffUpdate |= 0x20;
        return;
    }
    if (m_Params.pPitchLFO->fDelay != pPitchLFO->fDelay || m_Params.pPitchLFO->fFrequency != pPitchLFO->fFrequency || m_Params.pPitchLFO->fPitchModulation != pPitchLFO->fPitchModulation) {
        *m_Params.pPitchLFO = *pPitchLFO;
        m_Params.ffUpdate |= 0x20;
    }
}
