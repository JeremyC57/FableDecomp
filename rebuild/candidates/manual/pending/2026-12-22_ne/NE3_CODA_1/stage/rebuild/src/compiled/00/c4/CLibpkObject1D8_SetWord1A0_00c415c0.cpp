// CCoda3DSource::SetDirectHF(int value) -- keep a changed value and mark the parameter group for the next Commit
// Leaf: ?SetDirectHF@CCoda3DSource@@QAEXH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C415C0, thiscall.
// Name (descriptive, one source: GameCODA SDK 2.10): CODAApi.lib Coda3DSource.obj exports this symbol with a byte-identical body, no relocations; the
//   neighbours are the SDK members in SDK order. Field m_iDirectHF (retail +0x1A0), commit bit 0x400000.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODA3DSOURCE_SETTERS
#include "engine/CCoda3DSource.h"

void CCoda3DSource::SetDirectHF(int value)
{
    if (m_iDirectHF != value) {
        m_iDirectHF = value;
        m_ffCommit |= 0x400000;
    }
}
