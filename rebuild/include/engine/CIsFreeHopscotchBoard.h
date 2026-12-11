#ifndef FABLE_ENGINE_CISFREEHOPSCOTCHBOARD_H
#define FABLE_ENGINE_CISFREEHOPSCOTCHBOARD_H
// FableWin 02B9DDC0 records HasProperty, PeekTC and IsActionPointFree in order.
#ifdef FABLE_RETAIL_HOPSCOTCH_FILTER_BODY
#include "engine/CThingObject.h"
#include "engine/CTCUserActionPointBase.h"
#endif
class CThingObject;
class CIsFreeHopscotchBoard {
public:
#ifdef FABLE_RETAIL_HOPSCOTCH_FILTER_BODY
#if defined(FABLE_RETAIL_HOPSCOTCH_FILTER_CALLED) && defined(_MSC_VER) && !defined(FABLE_PORTABLE)
    __declspec(noinline)
#endif
    bool operator()(const CThingObject& thing) const
    {
        const CTCSingleUserActionPoints* action_points;
        if (thing.HasProperty(0x8000) && thing.PeekTC(&action_points) && action_points->IsActionPointFree())
            return true;
        return false;
    }
#else
    bool operator()(const CThingObject&) const;
#endif
};
#endif
