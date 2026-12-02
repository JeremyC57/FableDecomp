// Leaf: ?SetDirectLevel@CCoda2DSource@@QAEXH@Z
#define FABLE_RETAIL_CCODAEAX_DISPATCH
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CCODACONTEXT_CREATE2D
#include "engine/CCoda2DSource.h"

void CCoda2DSource::SetDirectLevel(int value)
{
    if (m_2D.iDirectLevel != value) {
        m_2D.iDirectLevel = value;
        m_Params.ffUpdate |= 0x2000;
    }
}
