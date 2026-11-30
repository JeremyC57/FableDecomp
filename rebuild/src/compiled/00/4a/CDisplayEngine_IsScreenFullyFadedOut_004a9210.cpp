// CDisplayEngine::IsScreenFullyFadedOut() const -- the screen fade is active and neither opening nor closing
// Leaf: ?IsScreenFullyFadedOut@CDisplayEngine@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004A9210: ScreenFadeOutInfo (+0xBC) Active, then Opening (+0xC9), then Closing (+0xC8).
// Header port (NF548, 2026-11-30; PLAN2 P5a, NF524 port_onto_header / R522-7): the free stand-in CDisplayEngine_IsScreenFullyFadedOut
//   replaced by the shared engine/CDisplayEngine.h: the out-of-line declaration under FABLE_RETAIL_CDISPLAYENGINE_REGIONLOADFADE (the
//   opt-in of the landed 0x004A3740 CWorld::UpdateRegionLoad, which names 0x004A9210) with the typed ScreenFadeOutInfo
//   (FABLE_RETAIL_CDISPLAYENGINE_SCREENFADEOUT) and CFadeInFadeOutBase's inline IsActive / IsOpening / IsClosing. Defined on the real
//   class in the FableWin.pdb spelling ?IsScreenFullyFadedOut@CDisplayEngine@@QBE_NXZ, which the table binds to this address (witness
//   0x004A2F10). Was ?CDisplayEngine_IsScreenFullyFadedOut@@YIHPAVCDisplayEngine@@@Z.
// NF550 (2026-11-30; F548-8): lands as one unit with 0x00439070, which no longer emits the 45-byte alpha-form IsScreenFullyFadedOut copy
//   that read NEQ here (NF532-3); the two remaining pick-any emitters 0x006D0830 / 0x007EC710 read EQ at 0x004A9210.
#define FABLE_RETAIL_CDISPLAYENGINE_SCREENFADEOUT
#define FABLE_RETAIL_CDISPLAYENGINE_ISSCREENFULLYFADEDOUT
#include "engine/CDisplayEngine.h"

namespace {
#pragma inline_depth(0)
bool UseIsScreenFullyFadedOut(const CDisplayEngine& engine)
{
    return engine.IsScreenFullyFadedOut();
}
#pragma inline_depth()
}
