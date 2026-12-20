// CCodaSource::UpdateEQFilter(_CEQFILTER**, _CEQFILTER*, const _CEQFILTER*) -- set or clear an optional EQ filter record; each change marks the EQ bit (0x100) of m_Params.ffUpdate
// Leaf: ?UpdateEQFilter@CCodaSource@@IAEXPAPAU_CEQFILTER@@PAU2@PBU2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C434A0, 143 bytes.
// Names (CX1 CX1_CODAFILT_1): GameCODA 2.10 SDK, one source (descriptive_names line): CODAApi.lib CodaSource.obj defines ?UpdateEQFilter@CCodaSource@@IAEXPAPAU_CEQFILTER@@PAU2@PBU2@@Z
//   strong, 143 bytes, byte-identical to retail (relocations aside). Protected. Was ?UpdateVolumeParams@CAudioObject@@QAEXPAPAUSVolumeParams@@PAU2@PBU2@@Z on a row-local model.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODASOURCE_EAX
#define FABLE_RETAIL_CCODASOURCE_FILTERS
#include "engine/CCodaSource.h"

void CCodaSource::UpdateEQFilter(_CEQFILTER** ppCurrent, _CEQFILTER* pStorage, const _CEQFILTER* pFilter)
{
    if (!pFilter) {
        if (*ppCurrent) {
            *ppCurrent = 0;
            m_Params.ffUpdate |= 0x100;
        }
        return;
    }
    if (!*ppCurrent) {
        *ppCurrent = pStorage;
        *pStorage = *pFilter;
        m_Params.ffUpdate |= 0x100;
        return;
    }
    if (pStorage->uiFreq != pFilter->uiFreq || pStorage->fGain != pFilter->fGain || pStorage->fQ != pFilter->fQ) {
        *pStorage = *pFilter;
        m_Params.ffUpdate |= 0x100;
    }
}
