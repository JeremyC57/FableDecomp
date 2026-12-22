// CCoda3DSource::SetMinDistance(float value) -- keep a changed value and mark the parameter group for the next Commit
// Leaf: ?SetMinDistance@CCoda3DSource@@QAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C41470, thiscall.
// Name (descriptive, one source: GameCODA SDK 2.10): CODAApi.lib Coda3DSource.obj exports this symbol with a byte-identical body, no relocations; the
//   neighbours are the SDK members in SDK order. Field m_fMinDistance (retail +0x180), commit bit 0x40000.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODA3DSOURCE_SETTERS
#include "engine/CCoda3DSource.h"

void CCoda3DSource::SetMinDistance(float value)
{
    if (m_fMinDistance != value) {
        m_fMinDistance = value;
        m_ffCommit |= 0x40000;
    }
}
