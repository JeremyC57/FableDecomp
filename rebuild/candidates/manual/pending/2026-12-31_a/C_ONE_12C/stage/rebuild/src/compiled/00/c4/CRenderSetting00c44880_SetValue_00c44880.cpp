// CCoda2DSource::SetReverbLevel(int iLevel) -- store the reverb level (+0x104) when it differs from the current one and mark it for the next commit (bit 14 of the update flags at +0x14)
// Leaf: ?SetReverbLevel@CCoda2DSource@@QAEXH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C44880, 28 bytes. Callees: none.
// Name: GameCODA SDK 2.10 CODAApi.lib Coda2DSource.obj. Callers: 0x00C36040 and 0x00C4EA30 (at 0x00C4EEBD), the EAX room level of a 2D source.
#define FABLE_RETAIL_CCODA2DSOURCE_SETREVERBLEVEL
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#include "engine/CCoda2DSource.h"

void CCoda2DSource::SetReverbLevel(int iLevel)
{
    if (m_2D.iReverbLevel != iLevel) {
        m_2D.iReverbLevel = iLevel;
        m_Params.ffUpdate |= 0x4000;
    }
}
