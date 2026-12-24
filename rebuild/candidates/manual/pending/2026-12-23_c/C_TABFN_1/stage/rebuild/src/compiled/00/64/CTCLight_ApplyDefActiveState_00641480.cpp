// CTCLight::OnInitialActivate() -- with a light def attached and not initialised yet, switch the light on or off as the def's StartActive says
// Leaf: ?OnInitialActivate@CTCLight@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00641480, 25 bytes, thiscall; slot 6 of the class table 0x0125A194.
// Name: Ego_r.pdb and FableWin.pdb. Was "ApplyDefActiveState".
// Callee: CTCLight::SetActive(bool) 0x006412B0 (the byte is widened with `movzx` and pushed).
// Shape: two early ways out, then the call; the last call stays `call ; ret`.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CLIGHTDEF
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#include "engine/CThing.h"
#include "engine/CTCLight.h"

void CTCLight::OnInitialActivate()
{
    if (!PLightDef.IsNull() && !Initialised)
        SetActive(PLightDef->StartActive);
}
