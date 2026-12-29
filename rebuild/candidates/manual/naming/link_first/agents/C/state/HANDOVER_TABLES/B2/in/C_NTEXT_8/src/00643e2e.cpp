// NPlayerGui::CDrawMiniMap::SetAsActive(bool active) -- store the active flag; when it goes off and the fader runs, let the fader close
// Leaf: ?SetAsActive@CDrawMiniMap@NPlayerGui@@QAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00643E2E.
// Name: Ego_r.pdb / FableWin.pdb.
#pragma optimize("s",on)
#define FABLE_RETAIL_CFADEINFADEOUTBASE_DECLS
#define FABLE_RETAIL_CFADEINFADEOUTBASE_ISACTIVE
#define FABLE_RETAIL_CRGBCOLOUR
#include "engine/CRGBColour.h"
#include "engine/CFadeInFadeOutBase.h"
#include "engine/NPlayerGui_CDrawBase.h"

namespace NPlayerGui {
// engine/CDrawMiniMap.h does not declare SetAsActive.
class CDrawMiniMap : public CDrawBase { public:
    unsigned char       _pad1[0xe9 - 0x28];
    bool                Active;                    // +0xe9
    unsigned char       _pad2[0x100 - 0xea];
    CFadeInFadeOutBase  FadeInOut;                 // +0x100
    void SetAsActive(bool active);
};
}

void NPlayerGui::CDrawMiniMap::SetAsActive(bool active)
{
    Active = active;
    if (!active && FadeInOut.IsActive())
        FadeInOut.Close();
}
