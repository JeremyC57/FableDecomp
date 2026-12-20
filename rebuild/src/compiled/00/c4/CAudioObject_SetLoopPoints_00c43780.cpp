// CCodaSource::SetLPFilter(const _CLPFILTER*) -- slot 6 of the GameCODA source vftable 0x012B5A88: set or clear the low-pass filter record (m_Params.pLPFilter / m_LPFilter)
// Leaf: ?SetLPFilter@CCodaSource@@UAEXPBU_CLPFILTER@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C43780, 21 bytes.
// Names (CX1 CX1_CODAFILT_1): GameCODA 2.10 SDK, one source (descriptive_names line): CODAApi.lib CodaSource.obj defines ?SetLPFilter@CCodaSource@@UAEXPBU_CLPFILTER@@@Z
//   strong, 21 bytes, byte-identical to retail (relocations aside). Was ?SetLoopPoints@CAudioObject@@UAEXPBUSLoopPoints@@@Z on a row-local model.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODASOURCE_EAX
#define FABLE_RETAIL_CCODASOURCE_FILTERS
#include "engine/CCodaSource.h"

void CCodaSource::SetLPFilter(const _CLPFILTER* pFilter)
{
    UpdateLPFilter(&m_Params.pLPFilter, &m_LPFilter, pFilter);
}
