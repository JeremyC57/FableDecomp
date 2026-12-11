#ifndef FABLE_ENGINE_CAIFILTER_NOOTHERYELLFORHELP_H
#define FABLE_ENGINE_CAIFILTER_NOOTHERYELLFORHELP_H
#ifdef FABLE_RETAIL_YELL_FILTER_PASS32
#include "stlport/fable_containers.h"
#include "engine/CAIStateGroupBase.h"
class CWorld;
class CAIFilter_NoOtherYellForHelp : public CAIStateGroupBase::CAIFilterBase {
public:
    CAIFilter_NoOtherYellForHelp(const CWorld& world) : World(world) {}
    virtual bool operator()() const;
private:
    const CWorld& World;
};
FABLE_STATIC_ASSERT(sizeof(CAIFilter_NoOtherYellForHelp)==8);
#endif
#endif
