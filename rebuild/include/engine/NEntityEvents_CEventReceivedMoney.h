#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTRECEIVEDMONEY_H
#define FABLE_ENGINE_NENTITYEVENTS_CEVENTRECEIVEDMONEY_H
// NEntityEvents::CEventReceivedMoney (new, LF12, kit LF12_EVTGDEL_2): RTTI .?AVCEventReceivedMoney@NEntityEvents@@ : NEntityEvents::CEventBase, vtable 0x01274210
// (rebuild/manifest/rtti-vtables-full.tsv: slot 1 GetType 0x0084AE40, slots 2-4 CEventBase's). Ego_r.pdb layout (struct_layouts_egor.tsv): 0x14 bytes,
// ThingGivingItem +0x08, Amount +0x10. Constructor: Ego_r.pdb / FableWin.pdb ??0CEventReceivedMoney@NEntityEvents@@ (retail 0x0084AE00, out of line).
// No destructor is declared: retail's is implicit (the deleting destructor destroys the intelligent pointer member, then stores only the
// CEventBase vtable 0x0124F2C4). CEventBase: the canonical five-slot base of NEntityEvents_CEventCreatureCharging.h with its inline empty
// destructor (FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR, set here only while CEventBase is still undefined). Needs FABLE_RETAIL_CINTELLIGENTPOINTER.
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
class CEventReceivedMoney : public CEventBase {
public:
    CEventReceivedMoney(CThing& giver, long amount);             // 0x0084AE00
    virtual EEventType GetType() const;                                  // slot 1, 0x0084AE40
private:
    CIntelligentPointer<CThing> ThingGivingItem;                // +0x08
    long Amount;                                                // +0x10
};
}
FABLE_STATIC_ASSERT_AT(28, sizeof(NEntityEvents::CEventReceivedMoney) == 0x14);
#endif // FABLE_ENGINE_NENTITYEVENTS_CEVENTRECEIVEDMONEY_H
