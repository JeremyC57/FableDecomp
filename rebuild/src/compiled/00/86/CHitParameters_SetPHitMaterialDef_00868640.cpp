// CHitParameters::SetPHitMaterialDef(CIVCountedPointer def) -- assign the counted material-def pointer at +0x4c from the by-value argument (release the old pointee when different, take the new one and count it), then the argument's own release at the end of the call
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00868640, length 80 bytes.
// Shape: the argument in esi, `this` in edi, the compare-first assignment, the parameter destroyed last, `ret 4`.
// Leaf: ?SetPHitMaterialDef@CHitParameters@@QAEXV?$CDefPointer@$$CBVCMaterialDef@@@@@Z
// (Ego_r.pdb / FableWin.pdb: the engine/CHitParameters.h FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT declaration. NF551 moved the body off the
// row-local CHitParameters / CIVCountedPointer models onto the header class and engine/CDefPointer.h: PHitMaterialDef +0x4c, the
// header's forced-inline compare-first assignment and destructor.)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT
#include "engine/CThing.h"
#include "engine/CHitParameters.h"

void CHitParameters::SetPHitMaterialDef(CDefPointer<const CMaterialDef> material)
{
    PHitMaterialDef = material;
}
