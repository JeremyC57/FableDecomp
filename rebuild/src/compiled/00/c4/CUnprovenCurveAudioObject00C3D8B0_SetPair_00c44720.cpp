// CCoda2DSource::SetLPFilter(const _CLPFILTER*) -- slot 6 of the 2D source vftable 0x012B7B88: the base setter; in stereo-filter mode (status bit 0x10000) the EQ and stereo records are dropped and the mode cleared
// Leaf: ?SetLPFilter@CCoda2DSource@@UAEXPBU_CLPFILTER@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C44720, 64 bytes.
// Names (CX1 CX1_CODAFILT_1): GameCODA 2.10 SDK, one source (descriptive_names line): CODAApi.lib Coda2DSource.obj defines ?SetLPFilter@CCoda2DSource@@UAEXPBU_CLPFILTER@@@Z
//   strong, 64 bytes, byte-identical to retail (relocations aside). Was ?SetPair@CUnprovenCurveAudioObject_00C3D8B0@@UAEXPBUCUnprovenAudioPair@@@Z on a row-local model.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODASOURCE_EAX
#define FABLE_RETAIL_CCODASOURCE_FILTERS
#define FABLE_RETAIL_CCODACONTEXT_CREATE2D
#define FABLE_RETAIL_CCODA2DSOURCE_FILTERS
#include "engine/CCoda2DSource.h"

void CCoda2DSource::SetLPFilter(const _CLPFILTER* pFilter)
{
    CCodaSource::SetLPFilter(pFilter);
    if (m_ffStatus & 0x10000) {
        m_Params.ffUpdate &= ~0x1100UL;
        m_Params.pEQFilter = 0;
        m_2D.pStereoLPFilter = 0;
        m_2D.pStereoEQFilter = 0;
        m_ffStatus &= ~0x10000UL;
    }
}
