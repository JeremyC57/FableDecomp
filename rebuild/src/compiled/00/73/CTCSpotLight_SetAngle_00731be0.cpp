// CTCSpotLight::SetAngle(float) -- gives the light its own angle in place of the definition's
// Leaf: ?SetAngle@CTCSpotLight@@QAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00731BE0, 16 bytes, `ret 4`.
// Name: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_CTCSPOTLIGHT_BASES
#define FABLE_RETAIL_CTCSPOTLIGHT_SPOTLIGHTINFO_CLASS_KEY
#define FABLE_RETAIL_JACK_FLASH_FRAME_PASS29              // declares SetAngle
#define FABLE_RETAIL_CSPOTLIGHTDEF
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCSpotLight.h"

void CTCSpotLight::SetAngle(float angle)
{
    Overridden = true;
    PLightInfo->Angle = angle;
}
