#if defined(FABLE_RETAIL_BUILDING_FILTERS_PASS33) && !defined(FABLE_ENGINE_CTHINGFILTER_HASBUILDINGASHOME_H)
#define FABLE_ENGINE_CTHINGFILTER_HASBUILDINGASHOME_H
#include "stlport/fable_containers.h"
class CThing;
class CThingAICreature;
class CThingFilter_HasBuildingAsHome : public std::unary_function<CThingAICreature,bool> {
public:
    explicit CThingFilter_HasBuildingAsHome(const CThing& building) : HomeBuilding(building) {}
    bool operator()(const CThingAICreature& creature) const;
private:
    const CThing& HomeBuilding;
};
#endif
