// Leaf: ??RCIsHitEventBlocked@NEntityEvents@@QBE_NPBVCEventHitBase@1@@Z
// public: bool __thiscall NEntityEvents::CIsHitEventBlocked::operator()(class NEntityEvents::CEventHitBase const *) const
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00810F50.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"
#include "engine/NEntityEvents_EventFilters.h"
#include "engine/NEntityEvents_CEventHitBase.h"
bool NEntityEvents::CIsHitEventBlocked::operator()(const CEventHitBase* event) const
{
    return event->PHitParams->IsBlocked();
}
