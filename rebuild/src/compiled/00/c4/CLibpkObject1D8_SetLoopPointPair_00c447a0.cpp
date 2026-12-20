// CCoda2DSource::SetStereoLPFilter(const _CLPFILTER*, const _CLPFILTER*) -- set or clear both low-pass records (the source's and the stereo one); when that marked the low-pass bit, the EQ records are dropped and stereo-filter mode (status 0x10000) set
// Leaf: ?SetStereoLPFilter@CCoda2DSource@@QAEXPBU_CLPFILTER@@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C447A0, 91 bytes.
// Names (CX1 CX1_CODAFILT_1): GameCODA 2.10 SDK, one source (descriptive_names line): CODAApi.lib Coda2DSource.obj defines ?SetStereoLPFilter@CCoda2DSource@@QAEXPBU_CLPFILTER@@0@Z
//   strong, 91 bytes, byte-identical to retail (relocations aside). Was ?SetLoopPointPair@CLibpkObject1D8@@QAEXPBUSLoopPoints@@0@Z on a row-local model.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODASOURCE_EAX
#define FABLE_RETAIL_CCODASOURCE_FILTERS
#define FABLE_RETAIL_CCODACONTEXT_CREATE2D
#define FABLE_RETAIL_CCODA2DSOURCE_FILTERS
#include "engine/CCoda2DSource.h"

void CCoda2DSource::SetStereoLPFilter(const _CLPFILTER* pLeft, const _CLPFILTER* pRight)
{
    UpdateLPFilter(&m_Params.pLPFilter, &m_LPFilter, pLeft);
    UpdateLPFilter(&m_2D.pStereoLPFilter, &m_StereoLPFilter, pRight);
    if (m_Params.ffUpdate & 0x80) {
        m_Params.ffUpdate = (m_Params.ffUpdate & ~0x100) | 0x1000;
        m_Params.pEQFilter = 0;
        m_2D.pStereoEQFilter = 0;
        m_ffStatus |= 0x10000;
    }
}
