// NGraphicAppearance::CTCGraphicAppearance::WasRenderedLastFrame() const -- whether the thing was seen in the last frame; always yes when its definition forces it or a movie runs
// Leaf: ?WasRenderedLastFrame@CTCGraphicAppearance@NGraphicAppearance@@QBE_NXZ
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x004BD200, 211 bytes.
// Callees: CTCBase::GetWorld 0x00686A70, CGameScriptInterface::IsInMovieSequence (slot 395), CWorld::GetFrame 0x0049D870,
// UpdateRenderedLastFrameFlag 0x004BC620.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_UPDATERENDEREDLASTFRAMEFLAG
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_WASRENDERED
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_GAMESCRIPTINTERFACE
#define FABLE_RETAIL_CWORLD_GETFRAMESTARTED3DRENDERING
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_NSCRIPT
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CWorld.h"
#include "engine/CGameScriptInterface.h"

namespace NGraphicAppearance {

bool CTCGraphicAppearance::WasRenderedLastFrame() const
{
    if (!ParentThing->GetPBaseDef().IsNull() && ParentThing->GetPBaseDef()->ForceRenderedLastFrameOverride)
        return true;
    if (GetWorld().GetGameScriptInterface().IsInMovieSequence())
        return true;
    if (FrameUpdatedWasRenderedFlag < CWorld::GetFrame()) {
        long frame = GetWorld().GetFrameStarted3DRendering();
        if (frame + 1 < CWorld::GetFrame())
            UpdateRenderedLastFrameFlag();
    }
    return RenderedLastFrame;
}

}
