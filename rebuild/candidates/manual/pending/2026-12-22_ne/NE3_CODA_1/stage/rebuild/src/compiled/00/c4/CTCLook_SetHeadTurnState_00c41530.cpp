// CCoda3DSource::SetConeInner(unsigned int value) -- keep a changed value and mark the parameter group for the next Commit
// Leaf: ?SetConeInner@CCoda3DSource@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C41530, thiscall.
// Name (descriptive, one source: GameCODA SDK 2.10): CODAApi.lib Coda3DSource.obj exports this symbol with a byte-identical body, no relocations; the
//   neighbours are the SDK members in SDK order. Field m_uiConeInner (retail +0x190), commit bit 0x100000.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODA3DSOURCE_SETTERS
#include "engine/CCoda3DSource.h"

void CCoda3DSource::SetConeInner(unsigned int value)
{
    if (m_uiConeInner != value) {
        m_uiConeInner = value;
        m_ffCommit |= 0x100000;
    }
}
