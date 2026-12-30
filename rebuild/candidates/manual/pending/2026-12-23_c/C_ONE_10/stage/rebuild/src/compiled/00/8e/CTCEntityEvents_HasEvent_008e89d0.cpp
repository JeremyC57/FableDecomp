// CTCEntityEvents::HasEvent(const TFilter& filter) const [TFilter = NEntityEvents::CIsEventOfType] -- true when any event of the filter type is in the event list
// Leaf: ??$HasEvent@VCIsEventOfType@NEntityEvents@@@CTCEntityEvents@@QBE_NABVCIsEventOfType@NEntityEvents@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008E89D0, 57 bytes (+ int3 padding to 64) (`ret 4`, bool in al).
// Callees: GetType (vtable slot 1) only; every filter is inline.
// Model: `this` is engine/CTCEntityEvents.h (Events +0x0c, opaque there: read through the local STLport list model);
// the event base and the filters are local models (CEventBase from Ego_r.pdb; CFilter_Bind3 holds its filters by reference).
// Shape: the same newest-first walk as the GetEvent siblings, but the event is read straight from the list
// node (`(*it).Data`), no counted-pointer copy, so there is no release block; rend() is re-read through `this`.
#define FABLE_RETAIL_VILLAGER_INTERACTION_EVENT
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
#include "engine/CCountedPointer.h"
#include "engine/NEntityEvents_EventFilters.h"
#include "engine/CTCEntityEvents.h"

template bool CTCEntityEvents::HasEvent<NEntityEvents::CIsEventOfType>(const NEntityEvents::CIsEventOfType&) const;
