// Flags: /O2 /Oy /W3
// Leaf: ??0CUIState@NUISystem@@QAE@ABVCUIStateDef@1@@Z
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COPY_FORCEINLINE_PASS26
#include "engine/NUISystem_CUIState.h"
#include "stlport/fable_containers.h"
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/NUISystem_CUIStateDef.h"
#include "engine/GFFloatToLongNear.h"
namespace NUISystem {
CUIState::CUIState(const CUIStateDef& def)
{
    Position = def.Position;
    Zoom = def.Zoom;
    long r = GFFloatToLongNear(def.Colour.R * 255.0f);
    long g = GFFloatToLongNear(def.Colour.G * 255.0f);
    long b = GFFloatToLongNear(def.Colour.B * 255.0f);
    long a = GFFloatToLongNear(def.Colour.A * 255.0f);
    Colour = CRGBColour((unsigned char)r, (unsigned char)g, (unsigned char)b, (unsigned char)a);
    UpdateTime = def.UpdateTime;
    StateChangeType = def.StateChangeType;
    StateChangeFlag = def.StateChangeFlag;
    LinearChange = def.LinearChange;
}
}
