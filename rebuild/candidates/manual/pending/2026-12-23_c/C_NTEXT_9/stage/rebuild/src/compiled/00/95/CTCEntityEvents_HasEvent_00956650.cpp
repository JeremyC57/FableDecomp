// CTCEntityEvents::HasEvent(const TFilter& filter) const [TFilter = NEntityEvents::CIsEventOfTypeCreatedAfter] -- true when any event of the filter type created after the filter frame is in the event list
// Leaf: ??$HasEvent@VCIsEventOfTypeCreatedAfter@NEntityEvents@@@CTCEntityEvents@@QBE_NABVCIsEventOfTypeCreatedAfter@NEntityEvents@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00956650, 70 bytes (`ret 4`, bool in al).
// Callees: GetType (vtable slot 1) only; every filter is inline.
// Classes: engine/CTCEntityEvents.h (Events +0x0c, std::list<CCountedPointer<CEventBase> >) and the CEventBase of
// engine/NEntityEvents_CEventCreatureCharging.h (WorldFrame +4). The filter {Type, WorldFrame} is the one of Ego_r.pdb; no header has it.
// Shape: the same newest-first walk as the GetEvent siblings, but the event is read straight from the list
// node, no counted-pointer copy, so there is no release block; rend() is re-read through `this`.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REVERSE
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_HASEVENT_DECL
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/NEntityEvents_EEventType.h"
#include "engine/NEntityEvents_CEventCreatureCharging.h"
#include "engine/CTCEntityEvents.h"

namespace NEntityEvents {
class CIsEventOfTypeCreatedAfter { public:
    EEventType Type;
    long       WorldFrame;
    bool operator()(const CEventBase* event) const { return event->GetType() == Type && event->WorldFrame > WorldFrame; }
};
}

// True when any event, newest first, passes the filter (the counted pointers are only read, not copied).
template <class TFilter>
bool CTCEntityEvents::HasEvent(const TFilter& filter) const
{
    for (std::list<CCountedPointer<NEntityEvents::CEventBase> >::const_reverse_iterator it = Events.rbegin(); it != Events.rend(); ++it)
    {
        if (filter((*it).Get()))
            return true;
    }
    return false;
}

template bool CTCEntityEvents::HasEvent<NEntityEvents::CIsEventOfTypeCreatedAfter>(const NEntityEvents::CIsEventOfTypeCreatedAfter&) const;
