// Leaf: ?RegisterMediaTime@CRendererPosPassThru@@QAEJPAUIMediaSample@@@Z
// Flags: /EHsc
#define FABLE_RETAIL_CBASEVIDEORENDERER
#include "engine/CBaseVideoRenderer.h"

class CRendererPosPassThru {                    // ctlutil.h; the bases (CPosPassThru, 0x1C bytes) are only spanned here
    unsigned char m_CPosPassThru[0x1c];
    CCritSec m_PositionLock;                    // +0x1c
    REFERENCE_TIME m_StartMedia;                // +0x38
    REFERENCE_TIME m_EndMedia;                  // +0x40
    int m_bReset;                               // +0x48
public:
    long RegisterMediaTime(IMediaSample* pMediaSample);
};

long CRendererPosPassThru::RegisterMediaTime(IMediaSample* pMediaSample)
{
    CAutoLock PassThruLock(&m_PositionLock);
    REFERENCE_TIME StartMedia;
    REFERENCE_TIME EndMedia;
    long hr = pMediaSample->GetTime(&StartMedia, &EndMedia);
    if (hr < 0)
        return hr;
    m_StartMedia = StartMedia;
    m_EndMedia = EndMedia;
    m_bReset = 0;
    return S_OK;
}
