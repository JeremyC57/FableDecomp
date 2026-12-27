#pragma optimize("s", on)
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_IMPLICIT_CTOR
#define FABLE_RETAIL_CAISTATEGROUP_FLYINGTHINGBASE_CTOR
#include "engine/CAIStateGroup_FlyingThingBase.h"

namespace {
class __declspec(novtable) CAIStateGroupBaseScaffold : public CAIStateGroupBase { public: CAIStateGroupBaseScaffold(); };
#pragma inline_depth(0)
CAIStateGroupBaseScaffold::CAIStateGroupBaseScaffold() { }
#pragma inline_depth()
}
#pragma optimize("", on)
CAIStateGroup_FlyingThingBase::CAIStateGroup_FlyingThingBase()
    : MinHeightToKeepAboveGround(0.0f)
    , MinHeightToKeepAboveGroundInFlight(2.0f)
    , MaxHeightAboveGround(10.0f)
    , FlightRange(10.0f)
{
}
