// CCoda3DSource::SetEQFilter(const _CEQFILTER*) -- slot 7 of the 3D source vftable 0x012B5AB0: the base setter, then the low-pass dirty bit and the low-pass record dropped
// Leaf: ?SetEQFilter@CCoda3DSource@@UAEXPBU_CEQFILTER@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C418A0, 31 bytes.
// Names (CX1 CX1_CODAFILT_1): GameCODA 2.10 SDK, one source (descriptive_names line): CODAApi.lib Coda3DSource.obj defines ?SetEQFilter@CCoda3DSource@@UAEXPBU_CEQFILTER@@@Z
//   strong, 31 bytes, byte-identical to retail (relocations aside). Was ?SetTriple@CUnprovenExclusiveAudioObject_00C3D910@@UAEXPBUCUnprovenAudioTriple@@@Z on a row-local model.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODASOURCE_EAX
#define FABLE_RETAIL_CCODASOURCE_FILTERS
#define FABLE_RETAIL_CCODA3DSOURCE_FILTERS
#include "engine/CCoda3DSource.h"

void CCoda3DSource::SetEQFilter(const _CEQFILTER* pFilter)
{
    CCodaSource::SetEQFilter(pFilter);
    m_Params.ffUpdate |= 0x80;
    m_Params.pLPFilter = 0;
}
