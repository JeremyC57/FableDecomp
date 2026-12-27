#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTHEROHASBEENSPOTTEDPICKPOCKETING_H
#define FABLE_ENGINE_NENTITYEVENTS_CEVENTHEROHASBEENSPOTTEDPICKPOCKETING_H
// NEntityEvents::CEventHeroHasBeenSpottedPickpocketing : NEntityEvents::CEventBase, class table 0x012781B0 (five slots; those not declared here are the base's).
// Names: constructor, GetType and GetLifeTime in Ego_r.pdb and FableWin.pdb; Ego_r.pdb layout (0x18 bytes): PTarget +0x08, PSpotter +0x10.
// The destructor is implicit in the original: the deleting destructor destroys the members and then stores only the class table of CEventBase, 0x0124F2C4.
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
class CEventHeroHasBeenSpottedPickpocketing : public CEventBase {
public:
    CEventHeroHasBeenSpottedPickpocketing(CThing* target, CThing* spotter);   // 0x008AB7B0
    virtual EEventType GetType() const;                       // slot 1, 0x008AB800
    virtual long GetLifeTime() const;                         // slot 3, 0x00810EB0
private:
    CIntelligentPointer<CThing> PTarget;                        // +0x08
    CIntelligentPointer<CThing> PSpotter;                       // +0x10
};
}
FABLE_STATIC_ASSERT(sizeof(NEntityEvents::CEventHeroHasBeenSpottedPickpocketing) == 0x18);
#endif // FABLE_ENGINE_NENTITYEVENTS_CEVENTHEROHASBEENSPOTTEDPICKPOCKETING_H
