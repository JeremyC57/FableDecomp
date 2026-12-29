// CDisplayEngine::PrepareForLoad() -- before a game is loaded: the screen fade-out counts as closing and no longer as opening, it is not locked, and the fade times are cleared
// Leaf: ?PrepareForLoad@CDisplayEngine@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00434AD0, thiscall, no arguments. Name: Ego_r.pdb / FableWin.pdb.
#define FABLE_RETAIL_CDISPLAYENGINE_SCREENFADEOUT
#define FABLE_RETAIL_CDISPLAYENGINE_PREPAREFORLOAD_DECL
#include "engine/CDisplayEngine.h"

void CDisplayEngine::PrepareForLoad()
{
    ScreenFadeOutInfo.Opening = false;
    ScreenFadeOutInfo.Closing = true;
    ScreenFadeOutLocked = false;
    ScreenFadeDuration = 0.0f;
    TimeSinceFadeStarted = 0.0f;
}
