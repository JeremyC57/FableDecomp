#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTTALKEDTOANYONE_H
#define FABLE_ENGINE_NENTITYEVENTS_CEVENTTALKEDTOANYONE_H
// NEntityEvents::CEventTalkedToAnyone : NEntityEvents::CEventBase, class table 0x01274270 (five slots; those not declared here are the base's).
// Names: constructor and GetType in Ego_r.pdb and FableWin.pdb; Ego_r.pdb layout (0x10 bytes): PThingTalkedTo +0x08.
// The destructor is implicit in the original: the deleting destructor destroys the member and then stores only the class table of CEventBase, 0x0124F2C4.
// CEventBase is the five-slot base of NEntityEvents_CEventCreatureCharging.h with its inline empty destructor. Needs FABLE_RETAIL_CINTELLIGENTPOINTER.
#include "rebuild_abi.h"
#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTBASE_DEFINED
#ifndef FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR
#define FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR
#endif
#endif
#include "engine/NEntityEvents_CEventCreatureCharging.h"
#include "engine/CIntelligentPointer.h"
class CThing;
namespace NEntityEvents {
class CEventTalkedToAnyone : public CEventBase {
public:
    CEventTalkedToAnyone(CThing& thing_talked_to);                 // 0x0084B100
    virtual EEventType GetType() const;                       // slot 1, 0x0084B140
private:
    CIntelligentPointer<CThing> PThingTalkedTo;                 // +0x08
};
}
FABLE_STATIC_ASSERT(sizeof(NEntityEvents::CEventTalkedToAnyone) == 0x10);
#endif // FABLE_ENGINE_NENTITYEVENTS_CEVENTTALKEDTOANYONE_H
