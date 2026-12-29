// NPlayerGui::CDrawMiniMap::Update(const CEnginePrimitivePrepareInfo& info) -- while the screen is faded out for a region load that shows the mini map, open the map fade (remembering the old active flag) and close it once the world reaches load stage 8; otherwise restore the active flag after a region change, start the fade for an active map or close it for an inactive one; then step the fade and mirror the world's mini-map enable flag into SetAsActive
// Leaf: ?Update@CDrawMiniMap@NPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0064401C, length 347 bytes, `ret 4`.
// Callees: CDisplayEngine::IsScreenFullyFadedOut @ 0x004A9210 (on the component's display engine, `[Component+28h]`), CWorld::
// IsDisplayingMiniMapOnRegionLoad @ 0x0049E9F0, CWorld::IsPerformingRegionLoad @ 0x0048DB13,
// CFadeInFadeOutBase::Open(float, float, CRGBColour) @ 0x00434840 and ::Update(float) @ 0x00434870, CDrawMiniMap::
// SetAsActive(bool) @ 0x00643E2E (landed). Float pool: 0.5f @ 0x0122F59C.
// Layout: engine/CDrawMiniMap.h minus 0x20 (the landed SetAsActive / IsFinishedClosing): World +0x0c, Component +0x10, Enabled +0xe8,
// Active +0xe9, OldActive +0xea, RegionChange +0xeb, FadeInOut +0x100 (CFadeInFadeOutBase: Active +0, Closing +0xc, Opening +0xd).
// CWorld: RegionLoadStatus +0x104, MiniMapEnabled +0xdd, MiniMapActiveBeforeDisabled +0xde (engine/CWorld.h).
// Shape: NPlayerGui module (`#pragma optimize("s", on)`); the by-value CRGBColour argument (user copy constructor) is built in its argument slot (stores R, G,
// B, A); the world pointer is named inside the third `&&` term; the fade close is the inline Close() (Opening = false, Closing = true).
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_SCREENFADE_CALLEES
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PEEKDISPLAYENGINE
#define FABLE_RETAIL_CDISPLAYENGINE_REGIONLOADFADE
#define FABLE_RETAIL_CDISPLAYENGINE_SCREENFADEOUT
#define FABLE_RETAIL_CFADEINFADEOUTBASE_DECLS
#define FABLE_RETAIL_CFADEINFADEOUTBASE_ISCLOSING
#define FABLE_RETAIL_CFADEINFADEOUTBASE_ISACTIVE
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CENGINEPRIMITIVEPREPAREINFO_INTERPOLATE
#include "fable_string.h"
#include "engine/CRGBColour.h"
#include "engine/CFadeInFadeOutBase.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/CDisplayEngine.h"
#include "engine/CEnginePrimitivePrepareInfo.h"
#include "engine/NPlayerGui_CDrawBase.h"

namespace NPlayerGui {
// engine/CDrawMiniMap.h does not declare SetAsActive 0x00643E2E.
class CDrawMiniMap : public CDrawBase { public:
    unsigned char       _pad1[0xe8 - 0x28];
    bool                Enabled;                   // +0xe8
    bool                Active;                    // +0xe9
    bool                OldActive;                 // +0xea
    bool                RegionChange;              // +0xeb
    unsigned char       _pad2[0x100 - 0xec];
    CFadeInFadeOutBase  FadeInOut;                 // +0x100
    void SetAsActive(bool active);                 // 0x00643E2E
    void Update(const CEnginePrimitivePrepareInfo& info);
};
}

void NPlayerGui::CDrawMiniMap::Update(const CEnginePrimitivePrepareInfo& info)
{
    CWorld* world;
    if (Component->PeekDisplayEngine().IsScreenFullyFadedOut() && World->IsDisplayingMiniMapOnRegionLoad() && (world = World)->IsPerformingRegionLoad()) {
        if (!RegionChange) {
            FadeInOut.Open(0.5f, 1.0f, CRGBColour(0, 0, 0, 255));
            OldActive = Active;
            Active = true;
            RegionChange = true;
        }
        else if (!FadeInOut.Closing && world->RegionLoadStatus == 8)
            FadeInOut.Close();
    }
    else {
        if (RegionChange) {
            Active = OldActive;
            RegionChange = false;
        }
        else if (Active) {
            if (!FadeInOut.Active)
                FadeInOut.Open(0.5f, 0.5f, CRGBColour(0, 0, 0, 255));
        }
        else if (FadeInOut.Active)
            FadeInOut.Close();
    }
    FadeInOut.Update(info.Interpolate.Current.GTPredictedTimeSinceLastRenderFrame);
    world = World;
    bool enabled = world->MiniMapEnabled;
    if (enabled != Enabled) {
        Enabled = enabled;
        if (enabled)
            SetAsActive(world->MiniMapActiveBeforeDisabled);
        else
            SetAsActive(false);
    }
}
