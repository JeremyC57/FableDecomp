// CTCSpotLight::OnAppearanceClear(): the CAGraphicAppearanceComponent override (retail RTTI, component-base vftable 0x01266FA4); the light
// primitive is gone with the appearance, so LightPrimitive (+0x20; +0x14 from the component base at +0x0C) is cleared.
// Leaf: ?OnAppearanceClear@CTCSpotLight@@UAEXXZ
// Naming (PLAN5 agent A, E3): was a stand-in member (?M@C00731aa0@@QAEXXZ) on a local model; now the override declared in engine/CTCSpotLight.h
// behind FABLE_RETAIL_CTCSPOTLIGHT_ONAPPEARANCECLEAR (the define prefix of the landed 0x00731EA0 OnAppearanceDraw).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CSPOTLIGHTDEF
#define FABLE_RETAIL_CTCSPOTLIGHT_BASES
#define FABLE_RETAIL_CTCSPOTLIGHT_ONAPPEARANCECLEAR
#include "engine/CThing.h"
#include "engine/CTCSpotLight.h"

void CTCSpotLight::OnAppearanceClear()
{
    LightPrimitive = 0;
}
