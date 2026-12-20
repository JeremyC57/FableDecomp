// CCodaSource::SetEQFilter(const _CEQFILTER*) -- slot 7 of the GameCODA source vftable 0x012B5A88: set or clear the EQ filter record (m_Params.pEQFilter / m_EQFilter)
// Leaf: ?SetEQFilter@CCodaSource@@UAEXPBU_CEQFILTER@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C437A0, 21 bytes.
// Names (CX1 CX1_CODAFILT_1): GameCODA 2.10 SDK, one source (descriptive_names line): CODAApi.lib CodaSource.obj defines ?SetEQFilter@CCodaSource@@UAEXPBU_CEQFILTER@@@Z
//   strong, 21 bytes, byte-identical to retail (relocations aside). Was ?SetVolumeParams@CAudioObject@@UAEXPBUSVolumeParams@@@Z on a row-local model.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODASOURCE_EAX
#define FABLE_RETAIL_CCODASOURCE_FILTERS
#include "engine/CCodaSource.h"

void CCodaSource::SetEQFilter(const _CEQFILTER* pFilter)
{
    UpdateEQFilter(&m_Params.pEQFilter, &m_EQFilter, pFilter);
}
