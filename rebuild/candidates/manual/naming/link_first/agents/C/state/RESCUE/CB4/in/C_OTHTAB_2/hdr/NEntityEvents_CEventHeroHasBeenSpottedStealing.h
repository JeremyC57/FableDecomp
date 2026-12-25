#ifndef FABLE_ENGINE_EVENT_SPOTTED_STEALING_H
#define FABLE_ENGINE_EVENT_SPOTTED_STEALING_H
#if defined(FABLE_RETAIL_DEED_FRAME_PASS29) || defined(FABLE_RETAIL_CEVENTHEROHASBEENSPOTTEDSTEALING_CANONICAL_BASE)
#include "engine/NEntityEvents_EEventType.h"
#ifdef FABLE_RETAIL_CEVENTHEROHASBEENSPOTTEDSTEALING_CANONICAL_BASE
// Retail opt-in: CEventBase with its five slots and the inline empty destructor (class table 0x0124F2C4) from NEntityEvents_CEventCreatureCharging.h; the
// overrides of the class table 0x012781E0 are declared and the destructor is implicit, as in the original.
#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTBASE_DEFINED
#ifndef FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR
#define FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR
#endif
#endif
#include "engine/NEntityEvents_CEventCreatureCharging.h"
#else
#include "engine/NEntityEvents_CEventHitBase.h"
#endif
#include "engine/CIntelligentPointer.h"
class CThing;
namespace NEntityEvents {
class CEventHeroHasBeenSpottedPickpocketing;
// Ego_d TPI 0xa8fb / 0xa8fa. Retail vtable 0x012781e0.
class CEventHeroHasBeenSpottedStealing : public CEventBase {
public:
    CEventHeroHasBeenSpottedStealing(CThing*, CThing*);
#ifndef FABLE_RETAIL_CEVENTHEROHASBEENSPOTTEDSTEALING_CANONICAL_BASE
    virtual ~CEventHeroHasBeenSpottedStealing();
#endif
    virtual EEventType GetType() const;
    virtual long GetLifeTime() const;
    static EEventType FABLE_FASTCALL StatGetType() { return EVENT_HERO_HAS_BEEN_SPOTTED_STEALING; }
private:
    CIntelligentPointer<CThing> PTarget;
    CIntelligentPointer<CThing> PSpotter;
};
// Ego_d TPI 0xa906 / 0xa905. FableWin constructor 01f2a770 and predicate 01f2fef0.
class CIsEventOfType {
public:
    explicit CIsEventOfType(EEventType type) : Type(type) {}
    bool operator()(const CEventBase* event) const { return event->GetType()==Type; }
private:
    EEventType Type;
};
}
FABLE_STATIC_ASSERT_AT(30, sizeof(NEntityEvents::CEventHeroHasBeenSpottedStealing)==24);
FABLE_STATIC_ASSERT_AT(31, sizeof(NEntityEvents::CIsEventOfType)==4);
#endif
#endif
