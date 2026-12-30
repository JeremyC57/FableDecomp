// CTCEntityEvents::HasEvent(const TFilter& filter) const [TFilter = CFilter_Bind3<NEntityEvents::CIsEventOfType, NEntityEvents::CIsEventCreatedAfter, NEntityEvents::CIsEventCreatedBeforeOrOn>] -- true when any event of the filter type created after the first frame and on or before the second is in the event list
// Leaf: ??$HasEvent@V?$CFilter_Bind3@VCIsEventOfType@NEntityEvents@@VCIsEventCreatedAfter@2@VCIsEventCreatedBeforeOrOn@2@@@@CTCEntityEvents@@QBE_NABV?$CFilter_Bind3@VCIsEventOfType@NEntityEvents@@VCIsEventCreatedAfter@2@VCIsEventCreatedBeforeOrOn@2@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D4F80, 91 bytes (`ret 4`, bool in al).
// Callees: GetType (vtable slot 1) only; every filter is inline.
// Model: `this` is engine/CTCEntityEvents.h (Events +0x0c, opaque there: read through the local STLport list model);
// the event base and the filters are local models (CEventBase from Ego_r.pdb; CFilter_Bind3 holds its filters by reference).
// Shape: the same newest-first walk as the GetEvent siblings, but the event is read straight from the list
// node (`(*it).Data`), no counted-pointer copy, so there is no release block; rend() is re-read through `this`.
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
#define FABLE_RETAIL_CTCENTITYEVENTS_HASEVENT_BODY_ONE
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/NEntityEvents_EEventType.h"
#include "engine/NEntityEvents_CEventCreatureCharging.h"
#include "engine/CTCEntityEvents.h"
#include "engine/CFilter_Bind3.h"

namespace NEntityEvents {
class CIsEventOfType { public:
    EEventType Type;
    bool operator()(const CEventBase* event) const { return event->GetType() == Type; }
};
class CIsEventCreatedAfter { public:
    long WorldFrame;
    bool operator()(const CEventBase* event) const { return event->WorldFrame > WorldFrame; }
};
class CIsEventCreatedBeforeOrOn { public:
    long WorldFrame;
    bool operator()(const CEventBase* event) const { return event->WorldFrame <= WorldFrame; }
};
}

typedef CFilter_Bind3<NEntityEvents::CIsEventOfType, NEntityEvents::CIsEventCreatedAfter, NEntityEvents::CIsEventCreatedBeforeOrOn> TEventFilter;
template bool CTCEntityEvents::HasEvent<TEventFilter>(const TEventFilter&) const;
