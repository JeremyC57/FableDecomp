// CTCEmoteIcon::DrawEmoteTypeText(const CEnginePrimitivePrepareInfo&) const -- the text over the head of a thing that is near the centre of detail
// Leaf: ?DrawEmoteTypeText@CTCEmoteIcon@@ABEXABVCEnginePrimitivePrepareInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0071AB20, 244 bytes, `ret 4`. It draws within 24 units (576 = 24 * 24).
// Callees: CTCBase::PeekWorld 0x00686A80, CThing::GetPos 0x004C73D0, CWorld::GetGameLODCentre (slot 8), CTCGraphicAppearance::GetStaticFocalPosIfLoaded 0x004C11F0,
// CTCBase::PeekComponent 0x00686D60, CEnginePrimitiveText 0x004C3120, CIEngine::AddPrimitive (slot 20), ~CWideString 0x0099B510.
// Global: g_EmoteTextHeight 0x01381044 (descriptive name).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STEALTH_DRAW
#define FABLE_RETAIL_C3DVECTOR_SQUAREDMAGNITUDE_ZYX
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTCBASE_COMPONENT
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_STATIC_FOCAL
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DATA
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_FORCEINLINE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CTCEMOTEICON_LIFETIME
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCEmoteIcon.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/EEngineInterpolationSet.h"
#include "engine/CEnginePrimitiveText.h"
#include "engine/CEnginePrimitivePrepareInfo.h"
#include "engine/CIEngine.h"

extern float g_EmoteTextHeight;                                          // 0x01381044

void CTCEmoteIcon::DrawEmoteTypeText(const CEnginePrimitivePrepareInfo& info) const
{
    const CWorld& world = PeekWorld();
    const C3DVector& pos = ParentThing->GetPos();
    if ((world.GetGameLODCentre() - pos).GetSquaredMagnitude() < 576.0f) {
        C3DVector focal;
        if (ParentThing->GetTCGraphicAppearance()->GetStaticFocalPosIfLoaded(focal)) {
            focal.Z += g_EmoteTextHeight;
            const CFontBank& font = PeekComponent().PeekDebugFont();
            CEnginePrimitiveText text(ParentThing->GetUniqueID(), focal, EmoteScale * 1.4f, EmoteText, font, CRGBColour(255, 255, 255, 255), true,
                                      ENGINE_INTERPOLATION_SET_ALWAYSUPDATE);
            info.Engine.AddPrimitive(text);
        }
    }
}
