// Leaf: ?Commit@CCodaContext@@QAEXXZ
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_SOUND_POSITION_WRAPPERS
#include "engine/CCodaContext.h"

void CCodaContext::Commit()
{
    m_ffUpdate |= 0x80000000u;
}
