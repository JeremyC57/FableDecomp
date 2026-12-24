// CCodaSource::SetMultiFuncLFO(const _CMULTIFUNCLFO* pMultiFuncLFO) -- set, change or remove the multi function oscillator
// Leaf: ?SetMultiFuncLFO@CCodaSource@@QAEXPBU_CMULTIFUNCLFO@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C43230, 189 bytes, thiscall `ret 4`. Only caller: the call at 0x00C35B99 (no row yet).
// Name: GameCODA SDK 2.10, CODAApi.lib CodaSource.obj (one source, descriptive_names line): 189 bytes in the SDK too.
// Shape: three cases: no record turns the pointer off, the first record is copied into the source and the pointer set, a later one is copied when a field differs.
#define FABLE_RETAIL_CCODASOURCE_PLAYBACK
#include "engine/CCodaSource.h"

void CCodaSource::SetMultiFuncLFO(const _CMULTIFUNCLFO* pMultiFuncLFO)
{
    if (!pMultiFuncLFO) {
        if (m_Params.pMultiLFO) {
            m_Params.pMultiLFO = 0;
            m_Params.ffUpdate |= 0x40;
        }
        return;
    }
    if (!m_Params.pMultiLFO) {
        m_Params.pMultiLFO = &m_MultiFuncLFO;
        m_MultiFuncLFO = *pMultiFuncLFO;
        m_Params.ffUpdate |= 0x40;
        return;
    }
    if (m_Params.pMultiLFO->fDelay != pMultiFuncLFO->fDelay || m_Params.pMultiLFO->fFrequency != pMultiFuncLFO->fFrequency || m_Params.pMultiLFO->fPitchModulation != pMultiFuncLFO->fPitchModulation || m_Params.pMultiLFO->fFilterCutOff != pMultiFuncLFO->fFilterCutOff || m_Params.pMultiLFO->iLevelModulation != pMultiFuncLFO->iLevelModulation) {
        *m_Params.pMultiLFO = *pMultiFuncLFO;
        m_Params.ffUpdate |= 0x40;
    }
}
