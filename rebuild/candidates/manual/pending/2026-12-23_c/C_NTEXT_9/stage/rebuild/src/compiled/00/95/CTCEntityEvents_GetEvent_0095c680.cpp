// CTCEntityEvents::GetEvent(TEvent** out, const TFilter& filter) const [TEvent = const NEntityEvents::CEventHitBy, TFilter = CFilter_Bind2<NEntityEvents::CIsHitEventHitByShot, NEntityEvents::CIsEventCreatedAfter>] -- the newest CEventHitBy event (type 0x1) that was a shot (0x00810F70), created after the frame
// Leaf: ??$GetEvent@$$CBVCEventHitBy@NEntityEvents@@V?$CFilter_Bind2@VCIsHitEventHitByShot@NEntityEvents@@VCIsEventCreatedAfter@2@@@@CTCEntityEvents@@QBE_NPAPBVCEventHitBy@NEntityEvents@@ABV?$CFilter_Bind2@VCIsHitEventHitByShot@NEntityEvents@@VCIsEventCreatedAfter@2@@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0095C680, 156 bytes (+ int3 padding to 160) (`ret 8`, bool in al).
// Callees: GetType (vtable slot 1), the filter callees named below, the count block DeleteFunc, operator delete 0x00BFE9BC.
// Label: the catalog says CIsHitEventHitByMelee; the call is 0x00810F70, the shot (ranged) test.
// Classes: all from the shared headers: engine/CTCEntityEvents.h (body of GetEvent, Events at +0x0c), engine/NEntityEvents_CEventHitBy.h,
// engine/NEntityEvents_EventFilters.h and engine/CFilter_Bind2.h (sizes from Ego_r.pdb: the empty filters are 1 byte,
// the CFilter_BindN hold their filters by reference).
// Shape: the loop copies each counted pointer (count ++ / -- with the DeleteFunc + operator delete release on
// both exits); rend() is re-read through `this` every iteration; *out is stored before the copy is released.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REVERSE
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_BODY
#define FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_BODY_TYPED
#define FABLE_RETAIL_CEVENTHITBASE_CANONICAL_BASE
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBY_TYPE
#define FABLE_RETAIL_NENTITYEVENTS_FRAME_FILTERS
#define FABLE_RETAIL_NENTITYEVENTS_FRAME_FILTERS_INLINE
#define FABLE_RETAIL_CTHING
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/NEntityEvents_CEventHitBy.h"
#include "engine/NEntityEvents_EventFilters.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CTCEntityEvents.h"

template bool CTCEntityEvents::GetEvent<const NEntityEvents::CEventHitBy, CFilter_Bind2<NEntityEvents::CIsHitEventHitByShot, NEntityEvents::CIsEventCreatedAfter > >(const NEntityEvents::CEventHitBy**, const CFilter_Bind2<NEntityEvents::CIsHitEventHitByShot, NEntityEvents::CIsEventCreatedAfter >&) const;
