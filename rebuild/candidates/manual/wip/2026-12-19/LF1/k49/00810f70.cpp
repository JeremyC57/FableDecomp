// NEntityEvents::CIsHitEventHitByShot::operator()(const CEventHitBase* pevent) const -- the hit event's parameters are a shot strike
// Leaf: ??RCIsHitEventHitByShot@NEntityEvents@@QBE_NPBVCEventHitBase@1@@Z
#define FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT
#define FABLE_RETAIL_COMBAT_SETSTRUCK_PASS29
#include "engine/CCountedPointer.h"
#include "engine/NEntityEvents_CEventHitBase.h"
#include "engine/NEntityEvents_EventFilters.h"

bool NEntityEvents::CIsHitEventHitByShot::operator()(const CEventHitBase* pevent) const
{
    return pevent->PHitParams->IsShotStrike();
}
