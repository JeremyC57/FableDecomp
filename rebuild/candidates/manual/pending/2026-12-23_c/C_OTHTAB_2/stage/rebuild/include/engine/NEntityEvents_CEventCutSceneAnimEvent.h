#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTCUTSCENEANIMEVENT_H
#define FABLE_ENGINE_NENTITYEVENTS_CEVENTCUTSCENEANIMEVENT_H
// NEntityEvents::CEventCutSceneAnimEvent : NEntityEvents::CEventBase, class table 0x0125C1CC (five slots; those not declared here are the base's).
// Names: constructor and GetType in one PDB; Ego_r.pdb layout (0x0C bytes): EventName +0x08.
// The destructor is implicit in the original: the deleting destructor destroys the member and then stores only the class table of CEventBase, 0x0124F2C4.
// CEventBase is the five-slot base of NEntityEvents_CEventCreatureCharging.h with its inline empty destructor. Needs FABLE_RETAIL_CCHARSTRING.
#include "rebuild_abi.h"
#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTBASE_DEFINED
#ifndef FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR
#define FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR
#endif
#endif
#include "engine/NEntityEvents_CEventCreatureCharging.h"
#include "fable_string.h"
namespace NEntityEvents {
class CEventCutSceneAnimEvent : public CEventBase {
public:
    CEventCutSceneAnimEvent(const CCharString& event_name) : EventName(event_name) { }   // inline: 0x00694020 has it expanded
    virtual EEventType GetType() const;                       // slot 1, 0x00692370
private:
    CCharString EventName;                                      // +0x08
};
}
FABLE_STATIC_ASSERT(sizeof(NEntityEvents::CEventCutSceneAnimEvent) == 0xc);
#endif // FABLE_ENGINE_NENTITYEVENTS_CEVENTCUTSCENEANIMEVENT_H
