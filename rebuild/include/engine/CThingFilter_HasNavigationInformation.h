#ifndef FABLE_ENGINE_CTHINGFILTER_HASNAVIGATIONINFORMATION_H
#define FABLE_ENGINE_CTHINGFILTER_HASNAVIGATIONINFORMATION_H
#ifdef FABLE_RETAIL_MAP_CACHED_VOLUMES_PASS26
#include "stlport/fable_containers.h"
class CThingPhysical;
// Ego_r type 35ab2 and the FableWin predicate identify its unary base and argument.
class CThingFilter_HasNavigationInformation : public std::unary_function<CThingPhysical,bool> {
public:
    bool operator()(const CThingPhysical&) const;
};
#ifdef FABLE_RETAIL_CTHINGSEARCHTOOLS_NAVIGATION_FILTERS_PASS33
#include "engine/CThingPhysical.h"
#include "engine/CTCPhysicsBase.h"
FABLE_FORCEINLINE bool CThingFilter_HasNavigationInformation::operator()(const CThingPhysical& thing) const
{
    const CTCPhysicsBase* physics=thing.GetPhysicsTC();
    if (physics && physics->HasNavigationLayers())
        return thing.CanBlockNavigatingCreature();
    return thing.CanBlockNavigatingCreature();
}
#endif
#endif
#endif
