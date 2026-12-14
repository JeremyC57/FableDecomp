#if defined(FABLE_RETAIL_BUILDING_FILTERS_PASS33) && !defined(FABLE_ENGINE_CTHINGFILTER_HASBUILDINGASWORKPLACE_H)
#define FABLE_ENGINE_CTHINGFILTER_HASBUILDINGASWORKPLACE_H
#include "stlport/fable_containers.h"
class CThing;
class CThingAICreature;
class CThingFilter_HasBuildingAsWorkPlace : public std::unary_function<CThingAICreature,bool> {
public:
    explicit CThingFilter_HasBuildingAsWorkPlace(const CThing& building) : WorkBuilding(building) {}
    bool operator()(const CThingAICreature& creature) const;
private:
    const CThing& WorkBuilding;
};
#endif
