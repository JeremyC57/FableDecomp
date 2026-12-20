// CTCEntityEvents::GetEvent(TEvent** out, const TFilter& filter) const [TEvent = NEntityEvents::CEventHitBy, TFilter = CFilter_Bind2<NEntityEvents::CIsEventCreatedAfter, NEntityEvents::CIsHitEventHitByExplosion>] -- the newest "hit by" event created after the frame that the explosion filter accepts
// Grade: RELOCATION_MATCH (152v152) -- retry12, model from chunk 337: the real STLport reverse_iterator (copy base, decrement the copy, compare base()) keeps `this` in ebp and re-reads the filter from its slot as retail does
// Leaf: ??$GetEvent@VCEventHitBy@NEntityEvents@@V?$CFilter_Bind2@VCIsEventCreatedAfter@NEntityEvents@@VCIsHitEventHitByExplosion@2@@@@CTCEntityEvents@@QBE_NPAPAVCEventHitBy@NEntityEvents@@ABV?$CFilter_Bind2@VCIsEventCreatedAfter@NEntityEvents@@VCIsHitEventHitByExplosion@2@@@@Z
// LF5 (link-first, 2026-12-20, ship-check fix): ported onto the shared headers, the form of the landed GetEvent instance 0x00738A80:
//   NEntityEvents::CEventBase / CEventHitBase from engine/NEntityEvents_CEventHitBase.h, CEventHitBy (StatGetType, the immediate 1) from
//   engine/NEntityEvents_CEventHitBy.h, the filters from engine/NEntityEvents_EventFilters.h (CIsHitEventHitByExplosion by the kit's opt-in;
//   its operator() is 0x00810F60, ??RCIsHitEventHitByExplosion@NEntityEvents@@QBE_NPBVCEventHitBase@1@@Z), CFilter_Bind2 from
//   engine/CFilter_Bind2.h and the event list from engine/CTCEntityEvents.h. CIsEventCreatedAfter::operator() is expanded inline in retail
//   (`cmp` of the event's WorldFrame, no call), so this unit gives the header's declaration its inline body.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0094E530, 152 bytes (+ int3 padding to 160) (`ret 8`, bool in al).
// Callees: GetType (vtable slot 1), CIsHitEventHitByExplosion::operator() 0x00810F60, the counted pointer's DeleteFunc, operator delete 0x00BFE9BC.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REVERSE
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTBASE_VSLOTS3
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBY_TYPE
#define FABLE_RETAIL_NENTITYEVENTS_CISHITEVENTHITBYEXPLOSION
#include "engine/CThing.h"
#include "engine/CTCEntityEvents.h"
#include "engine/NEntityEvents_CEventHitBy.h"
#include "engine/NEntityEvents_EventFilters.h"
#include "engine/CFilter_Bind2.h"

inline bool NEntityEvents::CIsEventCreatedAfter::operator()(const CEventBase* event) const
{
    return event->WorldFrame > WorldFrame;
}

template <class TEvent, class TFilter>
bool CTCEntityEvents::GetEvent(TEvent** out, const TFilter& filter) const
{
    for (std::list<CCountedPointer<NEntityEvents::CEventBase> >::const_reverse_iterator it = Events.rbegin(); it != Events.rend(); ++it)
    {
        CCountedPointer<NEntityEvents::CEventBase> event = *it;
        if (event->GetType() == TEvent::StatGetType())
        {
            TEvent* typed_event = GFDebugPDynamicCast(event.Get(), (TEvent*)0);
            if (filter(typed_event))
            {
                *out = typed_event;
                return true;
            }
        }
    }
    return false;
}

template bool CTCEntityEvents::GetEvent<NEntityEvents::CEventHitBy, CFilter_Bind2<NEntityEvents::CIsEventCreatedAfter, NEntityEvents::CIsHitEventHitByExplosion> >(NEntityEvents::CEventHitBy**, const CFilter_Bind2<NEntityEvents::CIsEventCreatedAfter, NEntityEvents::CIsHitEventHitByExplosion>&) const;
