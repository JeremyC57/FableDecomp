// Leaf: ?GetPDefaultHitLocation@CTCHitLocations@@QBEPBVCHitLocation@NHitLocations@@XZ
// Leaf: ?GetPDefaultHitLocation@CTCHitLocations@@QBEPBVCHitLocation@NHitLocations@@XZ
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCHitLocations.h"

const NHitLocations::CHitLocation* CTCHitLocations::GetPDefaultHitLocation() const
{
    return PDefaultHitLocation;
}
