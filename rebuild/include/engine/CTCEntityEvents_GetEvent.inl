#ifndef FABLE_ENGINE_CTCENTITYEVENTS_GETEVENT_INL
#define FABLE_ENGINE_CTCENTITYEVENTS_GETEVENT_INL
// FableWin GetEvent<CEventVillagerInteraction, CIsEventOfType> copies each
// counted event while checking its original type and applying the filter.
template<class E, class F>
bool CTCEntityEvents::GetEvent(E** out, const F& filter) const
{
    typedef std::list<CCountedPointer<NEntityEvents::CEventBase> > EventList;
    for (EventList::const_reverse_iterator it = Events.rbegin(); it != Events.rend(); ++it) {
        CCountedPointer<NEntityEvents::CEventBase> event = *it;
        if (event->GetType() == E::StatGetType()) {
            E* found = GFDebugPDynamicCast(event.get(), static_cast<E*>(0));
            if (filter(found)) {
                *out = found;
                return true;
            }
        }
    }
    return false;
}
#endif
