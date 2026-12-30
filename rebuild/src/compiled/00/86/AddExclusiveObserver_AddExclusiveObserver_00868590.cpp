// CHitParameters::SetHitLocation(NHitLocations::CHitLocation&)
// Leaf: ?SetHitLocation@CHitParameters@@QAEXAAVCHitLocation@NHitLocations@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00868590.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT
#include "engine/CThing.h"
#include "engine/CHitParameters.h"

void CHitParameters::SetHitLocation(NHitLocations::CHitLocation& location)
{
    PHitLocation = &location;
}
