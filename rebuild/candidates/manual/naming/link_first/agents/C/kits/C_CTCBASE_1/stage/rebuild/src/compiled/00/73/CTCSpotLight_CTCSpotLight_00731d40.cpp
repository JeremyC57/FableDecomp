// CTCSpotLight::CTCSpotLight(CThing& thing) -- CTCBase(thing) + the graphic-appearance component base, light info/def/primitive cleared, flicker factors 1.0, then register with the owner's graphic appearance
// Leaf: ??0CTCSpotLight@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00731D40, length 108 bytes (`ret 4`). Vtables (rtti-vtables.tsv): CTCSpotLight primary
// 0x01266FBC, CTCSpotLight's NGraphicAppearance::CAGraphicAppearanceComponent side 0x01266FA4 at +0xC; the component base's own
// vtable 0x0125A170 is stored first by its inline ctor (same as the landed CTCLight ctor 0x00640F00).
// Callees: CTCBase::CTCBase(CThing&) @ 0x00686800 (catalog "CEngineSubPrimitive2DClockSprite" is propagated),
// NGraphicAppearance::CTCGraphicAppearance::RegisterComponent @ 0x004BD390 (owner +0x64, passed the +0xC subobject; catalog
// "DoubleLinkedListInsertNode" is propagated); the def release is the inline CDefPointer reset (pointee vtable slot 1 = Destroy).
// Layout (retail = PDB CTCSpotLight 0x2C, engine/CTCSpotLight.h): CAGraphicAppearanceComponent +0x0C, PLightInfo (CCountedPointer
// <CSpotLightInfo>) +0x10/+0x14, PLightDef (CDefPointer<const CSpotLightDef>) +0x18, Overridden +0x1C, LightPrimitive +0x20,
// AccumilativeFlickerFactor +0x24, OldAccumilativeFlickerFactor +0x28.
// Shape: the assignments in retail store order (`Accum = Old = 1.0f` stores +0x28 first), then `PLightDef.Reset(0)`: the inline release of the old def
// (null test, count down, slot 1, zero) and the new null pointer stored again.
#define FABLE_RETAIL_VT_CTCSPOTLIGHT                     // every virtual function of the class, in the order of the FableWin.pdb class record
#define FABLE_RETAIL_CTCSPOTLIGHT_BASES                  // the class with its two bases
#define FABLE_RETAIL_CAGRAPHICAPPEARANCECOMPONENT_INLINE
#define FABLE_RETAIL_CTCSPOTLIGHT_SPOTLIGHTINFO_CLASS_KEY   // CSpotLightInfo is a class, as Ego_r.pdb and FableWin.pdb mangle it
#define FABLE_RETAIL_CSPOTLIGHTDEF
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RESET_ADOPT          // Reset with the body that the copies of the function have in Fable.exe
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCSpotLight.h"

namespace NGraphicAppearance {
class CTCGraphicAppearance { public:
    void RegisterComponent(CAGraphicAppearanceComponent& component);     // 0x004BD390
};
}

CTCSpotLight::CTCSpotLight(CThing& thing)
    : CTCBase(thing)
{
    AccumilativeFlickerFactor = OldAccumilativeFlickerFactor = 1.0f;
    LightPrimitive = 0;
    Overridden = false;
    PLightDef.Reset(0);
    ParentThing->GetTCGraphicAppearance()->RegisterComponent(*this);
}
