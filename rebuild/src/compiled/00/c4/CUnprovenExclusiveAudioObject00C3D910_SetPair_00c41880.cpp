// CCoda3DSource::SetLPFilter(const _CLPFILTER*) -- slot 6 of the 3D source vftable 0x012B5AB0: the base setter, then the EQ dirty bit and the EQ record dropped
// Leaf: ?SetLPFilter@CCoda3DSource@@UAEXPBU_CLPFILTER@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C41880, 31 bytes.
// Names (CX1 CX1_CODAFILT_1): GameCODA 2.10 SDK, one source (descriptive_names line): CODAApi.lib Coda3DSource.obj defines ?SetLPFilter@CCoda3DSource@@UAEXPBU_CLPFILTER@@@Z
//   strong, 31 bytes, byte-identical to retail (relocations aside). Was ?SetPair@CUnprovenExclusiveAudioObject_00C3D910@@UAEXPBUCUnprovenAudioPair@@@Z on a row-local model.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODASOURCE_EAX
#define FABLE_RETAIL_CCODASOURCE_FILTERS
#define FABLE_RETAIL_CCODA3DSOURCE_FILTERS
#include "engine/CCoda3DSource.h"

void CCoda3DSource::SetLPFilter(const _CLPFILTER* pFilter)
{
    CCodaSource::SetLPFilter(pFilter);
    m_Params.ffUpdate |= 0x100;
    m_Params.pEQFilter = 0;
}
