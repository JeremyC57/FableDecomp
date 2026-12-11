#ifndef FABLE_ENGINE_CTHINGFILTER_HASBUILDINGASHOMEORWORK_H
#define FABLE_ENGINE_CTHINGFILTER_HASBUILDINGASHOMEORWORK_H
#include "stlport/fable_containers.h"
class CThing;
class CThingAICreature;
class CThingFilter_HasBuildingAsHomeOrWork : public std::unary_function<CThingAICreature,bool> {
public:
    explicit CThingFilter_HasBuildingAsHomeOrWork(const CThing& building) : Building(building) {}
    bool operator()(const CThingAICreature&) const;
private:
    const CThing& Building;
};
#endif
