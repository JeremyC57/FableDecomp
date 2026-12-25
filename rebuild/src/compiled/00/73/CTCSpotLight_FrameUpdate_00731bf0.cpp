// CTCSpotLight::FrameUpdate() -- random walk of the flicker factor by the flicker amount of the light, kept between 1 - flicker and 1
// Leaf: ?FrameUpdate@CTCSpotLight@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00731BF0, 169 bytes; slot 9 of the class table 0x01266FBC.
// Name: FableWin.pdb and the class table. Callees: CTCBase::GetPLocalSeed 0x00686DB0, GFFloatRandom(float range, unsigned long* seed) 0x004978A0.
// Shape: the flicker is the chosen amount times the double 0.1, kept in a named float (the compare uses the product before the store); the speed is a named
// float copied before the calls; the clamp is `if (< low) low; else if (> 1) 1`.
#define FABLE_RETAIL_VT_CTCSPOTLIGHT
#define FABLE_RETAIL_CTCSPOTLIGHT_BASES
#define FABLE_RETAIL_CTCSPOTLIGHT_SPOTLIGHTINFO_CLASS_KEY   // CSpotLightInfo is a class, as Ego_r.pdb and FableWin.pdb mangle it
#define FABLE_RETAIL_CSPOTLIGHTDEF
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_LOCALSEED                // CTCBase::GetPLocalSeed 0x00686DB0
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCSpotLight.h"
float __fastcall GFFloatRandom(float range, unsigned long* seed);  // 0x004978A0

void CTCSpotLight::FrameUpdate()
{
    OldAccumilativeFlickerFactor = AccumilativeFlickerFactor;
    float flicker = (Overridden ? PLightInfo->Flicker : PLightDef->Flicker) * 0.1;
    if (flicker > 0.00390625f) {
        float speed = PLightDef->FlickerSpeed;
        AccumilativeFlickerFactor += (GFFloatRandom(1.0f, GetPLocalSeed()) - 0.5f) * speed * flicker;
        float low = 1.0f - flicker;
        if (AccumilativeFlickerFactor < low)
            AccumilativeFlickerFactor = low;
        else if (AccumilativeFlickerFactor > 1.0f)
            AccumilativeFlickerFactor = 1.0f;
    }
}
