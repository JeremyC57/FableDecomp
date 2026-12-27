#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTHEROHASBEENSPOTTEDPICKINGLOCK_H
#define FABLE_ENGINE_NENTITYEVENTS_CEVENTHEROHASBEENSPOTTEDPICKINGLOCK_H
// NEntityEvents::CEventHeroHasBeenSpottedPickingLock : NEntityEvents::CEventBase, class table 0x012781C8 (five slots; those not declared here are the base's).
// Names: constructor and GetLifeTime in Ego_r.pdb and FableWin.pdb, GetType in one of them; Ego_r.pdb layout (0x18 bytes): PTarget +0x08, PSpotter +0x10.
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
class CEventHeroHasBeenSpottedPickingLock : public CEventBase {
public:
    CEventHeroHasBeenSpottedPickingLock(CThing* target, CThing* spotter);   // 0x008AB840
    virtual EEventType GetType() const;                       // slot 1, 0x008AB890
    virtual long GetLifeTime() const;                         // slot 3, 0x00810EC0
private:
    CIntelligentPointer<CThing> PTarget;                        // +0x08
    CIntelligentPointer<CThing> PSpotter;                       // +0x10
};
}
FABLE_STATIC_ASSERT(sizeof(NEntityEvents::CEventHeroHasBeenSpottedPickingLock) == 0x18);
#endif // FABLE_ENGINE_NENTITYEVENTS_CEVENTHEROHASBEENSPOTTEDPICKINGLOCK_H
