// CTCSpotLight::~CTCSpotLight() -- spot-light component dtor: forget the light primitive, release the spot-light def and the shared light info, restore the appearance-component vtable, then ~CTCBase
// Leaf: ??1CTCSpotLight@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00731DB0, 98 bytes, tail jump to the base destructor.
// Identity (proven): the first stores are vtable 0x01266FBC (+0x00) and 0x01266FA4 (+0x0C), RTTI `.?AVCTCSpotLight@@`
//   (rtti_bases: CTCBase@0; NGraphicAppearance::CAGraphicAppearanceComponent@12); the sole caller 0x00732693 is the scalar
//   deleting dtor 0x00732690, slot 0 of 0x01266FBC. Ego_r.pdb ??1CTCSpotLight@@UAE@XZ. The final store 0x0125A170 is
//   CAGraphicAppearanceComponent's own vtable (its inline user dtor), as in the landed ~CTCLight 0x00640F80.
// Callees: the def's virtual Delete (slot 1), the info block's __fastcall DeleteFunc, operator delete 0x00BFE9BC,
//   CTCBase::~CTCBase 0x00686830 (tail jump).
// Layout: engine/CTCSpotLight.h: PLightInfo +0x10 (CCountedPointer<CTCSpotLight::CSpotLightInfo>), PLightDef +0x18,
//   Overridden +0x1C, LightPrimitive +0x20, AccumilativeFlickerFactor +0x24, OldAccumilativeFlickerFactor +0x28.
// Shape: the body is `LightPrimitive = 0;` (one zero register for every clear); members in reverse order.
#define FABLE_RETAIL_VT_CTCSPOTLIGHT                     // every virtual function of the class, in the order of the FableWin.pdb class record
#define FABLE_RETAIL_CTCSPOTLIGHT_BASES                  // the class with its two bases
#define FABLE_RETAIL_CAGRAPHICAPPEARANCECOMPONENT_INLINE
#define FABLE_RETAIL_CTCSPOTLIGHT_SPOTLIGHTINFO_CLASS_KEY   // CSpotLightInfo is a class, as Ego_r.pdb and FableWin.pdb mangle it
#define FABLE_RETAIL_CSPOTLIGHTDEF
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCSpotLight.h"

CTCSpotLight::~CTCSpotLight()
{
    LightPrimitive = 0;
}
