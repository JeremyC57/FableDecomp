// CAIBrain::GetUpdateZone(long distance) const -- the last of the brain's update zones whose distance lies below `distance`, or null
// Leaf: ?GetUpdateZone@CAIBrain@@ABEPBVCBrainUpdateZone@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0088B910, 101 bytes (+ int3 padding). No callees.
// Classes: the shared headers.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_FLIGHT_PASS29
#define FABLE_RETAIL_CAIBRAIN_LIFETIME
#define FABLE_RETAIL_CAIBRAIN_UPDATE
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
#include "engine/CBrainUpdateZone.h"
class CBrainDef;
#include "engine/CAIBrain.h"

const CBrainUpdateZone* CAIBrain::GetUpdateZone(long distance) const
{
    const CBrainUpdateZone* found = 0;
    for (unsigned long i = 0; i < UpdateZones.size(); ++i)
        if (UpdateZones[i].Distance < distance)
            found = &UpdateZones[i];
    return found;
}
