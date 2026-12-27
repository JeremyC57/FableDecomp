#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTDIED_H
#define FABLE_ENGINE_NENTITYEVENTS_CEVENTDIED_H
#if defined(FABLE_RETAIL_EPIC_SPELL_FRAME_PASS31) || defined(FABLE_RETAIL_CEVENTDIED_CANONICAL_BASE)
// Ego_r and FableWin class layouts, with the native STLport container sizes.
#ifdef FABLE_RETAIL_CEVENTDIED_CANONICAL_BASE
// Retail opt-in: CEventBase with its five slots and the inline empty destructor (class table 0x0124F2C4) from NEntityEvents_CEventCreatureCharging.h; the
// overrides of the class table 0x0125AAF4 are declared and the destructor is implicit, as in the original.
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
class CEventDied : public CEventBase {
public:
    CEventDied(CThing* killed_by, CThing* dead_body);
#ifdef FABLE_RETAIL_CEVENTDIED_CANONICAL_BASE
    virtual EEventType GetType() const;                      // slot 1, 0x00669350
    virtual void OnAdd(const CTCEntityEvents& events);       // slot 2, 0x008115A0
#endif
private:
    CIntelligentPointer<CThing> PKilledBy;
    CIntelligentPointer<CThing> PDeadBody;
};
}
FABLE_STATIC_ASSERT_AT(16, sizeof(NEntityEvents::CEventDied) == 0x18);
#endif
#endif
