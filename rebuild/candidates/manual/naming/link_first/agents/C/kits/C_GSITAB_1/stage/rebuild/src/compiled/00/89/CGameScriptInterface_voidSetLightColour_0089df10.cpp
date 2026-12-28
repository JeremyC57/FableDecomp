// CGameScriptInterface::SetLightColour(const CScriptThing& thing, const CRGBColour& colour) const -- set the colour of a light that is overridden
// Leaf: ?SetLightColour@CGameScriptInterface@@UBEXABVCScriptThing@@ABVCRGBColour@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0089DF10, slot 545 of the class table 0x01260F0C (its one reference).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CLIGHTDEF
#define FABLE_RETAIL_CTCLIGHT_ACTIVE_PASS27
#define FABLE_RETAIL_CTCLIGHT_ISOVERRIDDEN
#include "engine/CGameScriptInterface.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CThing.h"
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CTCLight.h"

void CGameScriptInterface::SetLightColour(const CScriptThing& thing, const CRGBColour& colour) const
{
    if (thing.IsAlive()) {
        CThing* p = thing.GetPThing();
        CTCLight* light;
        if (p->GetTC(TCI_LIGHT, &light))
            if (light->IsOverridden())
                light->SetColour(colour);
    }
}
