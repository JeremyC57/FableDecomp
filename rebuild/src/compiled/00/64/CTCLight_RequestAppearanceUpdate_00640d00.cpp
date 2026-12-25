// CTCLight::FrameUpdate() -- an active light whose definition is a daylight attenuator marks its thing as rendered this frame
// Leaf: ?FrameUpdate@CTCLight@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00640D00, length 28 bytes; slot 9 of the class table 0x0125A194.
// Name: FableWin.pdb and the class table (slot 9, behind HasFrameUpdate). Callee: CThing::SetAsRenderedThisFrame 0x004C7590.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CLIGHTDEF
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCLight.h"

void CTCLight::FrameUpdate()
{
    if (Active && PLightDef->DaylightAttenuator)
        ParentThing->SetAsRenderedThisFrame(4);
}
