#ifndef FABLE_ENGINE_CISTRIGGERACTIVATED_H
#define FABLE_ENGINE_CISTRIGGERACTIVATED_H
#ifdef FABLE_RETAIL_CTCACTIVATIONTRIGGER_PASS32
#include "engine/CTCActivationTrigger.h"
#include "engine/CThing.h"
#include "stlport/fable_containers.h"
class CIsTriggerActivated : public std::unary_function<const CThing*, bool> {
public:
    bool operator()(const CThing* pthing) const {
        const CTCActivationTrigger* ptc_trigger;
        pthing->PeekTC(&ptc_trigger);
        return ptc_trigger->IsActivated();
    }
};
#endif
#endif
