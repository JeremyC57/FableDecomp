// Leaf: ?SetLightDef@CTCLight@@QAEXABV?$CDefPointer@$$CBVCLightDef@@@@@Z
// CTCLight::SetLightDef(const CDefPointer<const CLightDef>& def) -- switch the light to overridden (inlined SetOverridden(true)) and copy the def's colour, radii, flicker and inverted flag into the private light info
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00640E60, length 148 bytes (`ret 4`).
// Callees: operator delete @ 0x00BFE9BC, operator new @ 0x00BFEA1A (0x18-byte CLightInfo), CCountedPointer<CTCLight::CLightInfo>::Reset
// @ 0x00641EB0 -- all from the inlined SetOverridden(true) (out of line at 0x00640DF0, same body with the argument folded to 1).
// Layout: as SetOverridden 0x00640DF0; PDB CLightDef: Colour +0x28, InnerRadius +0x30, OuterRadius +0x34, Flicker +0x38, Inverted +0x58.
// Shape: each copy re-reads def.Object and PLightInfo.Data (stores may alias); floats copy through integer registers.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CLIGHTDEF
#define FABLE_RETAIL_CTCLIGHT_DRAWLIGHT
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_DECL_ONLY
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CRGBColour.h"
#include "engine/CTCLight.h"

// 0x00640DF0, an ordinary member of this unit (tc_light.obj) that stands before its user; VC7.1 expands it below. The row 0x00640DF0 is a thin row
// of this file.
void CTCLight::SetOverridden(bool overridden)
{
    if (Overridden != overridden) {
        if (Overridden)
            PLightInfo.ReleaseData();
        Overridden = overridden;
        if (overridden)
            PLightInfo.Reset(new CLightInfo);
    }
}

void CTCLight::SetLightDef(const CDefPointer<const CLightDef>& def)
{
    SetOverridden(true);
    PLightInfo->Colour = def->Colour;
    PLightInfo->InnerRadius = def->InnerRadius;
    PLightInfo->OuterRadius = def->OuterRadius;
    PLightInfo->Flicker = def->Flicker;
    PLightInfo->Inverted = def->Inverted;
}
