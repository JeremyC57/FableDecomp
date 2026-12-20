// CCodaSource::UpdateLPFilter(_CLPFILTER**, _CLPFILTER*, const _CLPFILTER*) -- set or clear an optional low-pass filter record; each change marks the low-pass bit (0x80) of m_Params.ffUpdate
// Leaf: ?UpdateLPFilter@CCodaSource@@IAEXPAPAU_CLPFILTER@@PAU2@PBU2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C43420, 116 bytes.
// Names (CX1 CX1_CODAFILT_1): GameCODA 2.10 SDK, one source (descriptive_names line): CODAApi.lib CodaSource.obj defines ?UpdateLPFilter@CCodaSource@@IAEXPAPAU_CLPFILTER@@PAU2@PBU2@@Z
//   strong, 116 bytes, byte-identical to retail (relocations aside). Protected. Was ?UpdateLoopPoints@CAudioObject@@QAEXPAPAUSLoopPoints@@PAU2@PBU2@@Z on a row-local model.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODASOURCE_EAX
#define FABLE_RETAIL_CCODASOURCE_FILTERS
#include "engine/CCodaSource.h"

void CCodaSource::UpdateLPFilter(_CLPFILTER** ppCurrent, _CLPFILTER* pStorage, const _CLPFILTER* pFilter)
{
    if (!pFilter) {
        if (*ppCurrent) {
            *ppCurrent = 0;
            m_Params.ffUpdate |= 0x80;
        }
        return;
    }
    if (!*ppCurrent) {
        *ppCurrent = pStorage;
        *pStorage = *pFilter;
        m_Params.ffUpdate |= 0x80;
        return;
    }
    if (pStorage->uiFreq != pFilter->uiFreq || pStorage->fQ != pFilter->fQ) {
        *pStorage = *pFilter;
        m_Params.ffUpdate |= 0x80;
    }
}
