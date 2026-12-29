// NPlayerGui::CDrawMiniMap::SetAsActive(bool active) -- store the active flag; when it goes off and the fader runs, let the fader close
// Leaf: ?SetAsActive@CDrawMiniMap@NPlayerGui@@QAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00643E2E.
// Name: Ego_r.pdb / FableWin.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_TYPED_PASS26
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_SETASACTIVE_DECL
#pragma optimize("s",on)
#define FABLE_RETAIL_CFADEINFADEOUTBASE_DECLS
#define FABLE_RETAIL_CFADEINFADEOUTBASE_ISACTIVE
#define FABLE_RETAIL_CRGBCOLOUR
#include "fable_string.h"
#include "engine/CRGBColour.h"
#include "engine/CFadeInFadeOutBase.h"
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CDrawMiniMap.h"


void NPlayerGui::CDrawMiniMap::SetAsActive(bool active)
{
    Active = active;
    if (!active && FadeInOut.IsActive())
        FadeInOut.Close();
}
