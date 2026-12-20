#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTKILLLOCKED_H
#define FABLE_ENGINE_NENTITYEVENTS_CEVENTKILLLOCKED_H
#ifdef FABLE_RETAIL_CEVENTKILLLOCKED_CANONICAL_BASE
// LF12 opt-in (link-first, kit LF12_EVTGDEL_2, row 0x0087FF30): NEntityEvents::CEventBase from the canonical event header (retail vtable
// 0x0124F2C4: five slots, the inline empty destructor; FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR, set here only while CEventBase is still
// undefined), as Kicked.h's FABLE_RETAIL_CEVENTKICKED_CANONICAL_BASE, in place of NEntityEvents_CEventHitBase.h's base: retail's ~CEventKillLocked
// destructor is implicit (its deleting destructor destroys the intelligent pointer member, then stores only the CEventBase vtable).
#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTBASE_DEFINED
#ifndef FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR
#define FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR
#endif
#endif
#include "engine/NEntityEvents_CEventCreatureCharging.h"
class CThing;
#else
#include "engine/NEntityEvents_CEventHitBase.h"
#endif
#include "engine/CIntelligentPointer.h"
namespace NEntityEvents {
class CEventKillLocked : public CEventBase {
public:
    CEventKillLocked(const CThing*);
    virtual EEventType GetType() const;
    virtual long GetLifeTime() const;
private:
    CIntelligentPointer<const CThing> PKiller;
};
}
#endif
