// Leaf: ?SetPitch@CCodaSource@@QAEXM@Z
// CCodaSource::SetPitch(float fPitch) -- sets the pitch and marks it changed (GameCODA SDK 2.10, CodaSource.obj)
#define FABLE_RETAIL_CCODASOURCE_SETPITCH_ONE
#include "engine/CCodaSource.h"

void CCodaSource::SetPitch(float fPitch)
{
    if (m_Params.fPitch != fPitch) {
        m_Params.fPitch = fPitch;
        m_Params.ffUpdate |= 4;
    }
}
