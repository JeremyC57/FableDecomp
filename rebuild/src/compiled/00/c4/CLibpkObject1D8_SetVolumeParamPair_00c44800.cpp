// CCoda2DSource::SetStereoEQFilter(const _CEQFILTER*, const _CEQFILTER*) -- set or clear both EQ records (the source's and the stereo one); when that marked the EQ bit, the low-pass records are dropped and stereo-filter mode (status 0x10000) set
// Leaf: ?SetStereoEQFilter@CCoda2DSource@@QAEXPBU_CEQFILTER@@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C44800, 92 bytes.
// Names (CX1 CX1_CODAFILT_1): GameCODA 2.10 SDK, one source (descriptive_names line): CODAApi.lib Coda2DSource.obj defines ?SetStereoEQFilter@CCoda2DSource@@QAEXPBU_CEQFILTER@@0@Z
//   strong, 92 bytes, byte-identical to retail (relocations aside). Was ?SetVolumeParamPair@CLibpkObject1D8@@QAEXPBUSVolumeParams@@0@Z on a row-local model.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODASOURCE_EAX
#define FABLE_RETAIL_CCODASOURCE_FILTERS
#define FABLE_RETAIL_CCODACONTEXT_CREATE2D
#define FABLE_RETAIL_CCODA2DSOURCE_FILTERS
#include "engine/CCoda2DSource.h"

void CCoda2DSource::SetStereoEQFilter(const _CEQFILTER* pLeft, const _CEQFILTER* pRight)
{
    UpdateEQFilter(&m_Params.pEQFilter, &m_EQFilter, pLeft);
    UpdateEQFilter(&m_2D.pStereoEQFilter, &m_StereoEQFilter, pRight);
    if (m_Params.ffUpdate & 0x100) {
        m_Params.ffUpdate = (m_Params.ffUpdate & ~0x80) | 0x1000;
        m_Params.pLPFilter = 0;
        m_2D.pStereoLPFilter = 0;
        m_ffStatus |= 0x10000;
    }
}
