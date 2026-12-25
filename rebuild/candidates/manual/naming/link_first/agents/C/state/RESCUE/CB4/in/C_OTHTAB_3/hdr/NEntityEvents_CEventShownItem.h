#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTSHOWNITEM_H
#define FABLE_ENGINE_NENTITYEVENTS_CEVENTSHOWNITEM_H
// NEntityEvents::CEventShownItem : NEntityEvents::CEventBase, class table 0x012723D8 (five slots; those not declared here are the base's).
// Names: constructor, destructor, GetType and the two getters in FableWin.pdb, the first three also in Ego_r.pdb; Ego_r.pdb layout (0x18 bytes):
// ThingShowingItem +0x08, ItemShown +0x10. The class records of both PDBs have the destructor as written in the source.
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
class CEventShownItem : public CEventBase {
public:
    CEventShownItem(CThing& thing_showing_item, CThing& item_shown);   // 0x0084AEE0
    virtual ~CEventShownItem();                               // slot 0 (deleting destructor 0x00812130), 0x008116D0
    virtual EEventType GetType() const;                       // slot 1, 0x00812100
private:
    CIntelligentPointer<CThing> ThingShowingItem;             // +0x08
    CIntelligentPointer<CThing> ItemShown;                    // +0x10
};
}
FABLE_STATIC_ASSERT(sizeof(NEntityEvents::CEventShownItem) == 0x18);
#endif // FABLE_ENGINE_NENTITYEVENTS_CEVENTSHOWNITEM_H
