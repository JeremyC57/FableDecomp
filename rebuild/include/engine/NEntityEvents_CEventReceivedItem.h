#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTRECEIVEDITEM_H
#define FABLE_ENGINE_NENTITYEVENTS_CEVENTRECEIVEDITEM_H
#if defined(FABLE_RETAIL_GIVE_ITEM_ACTION_PASS26) || defined(FABLE_RETAIL_NENTITYEVENTS_CEVENTRECEIVEDITEM)
// FABLE_RETAIL_NENTITYEVENTS_CEVENTRECEIVEDITEM (agent BEH35, 2026-12-07; rows 0x0084AE80 ctor, 0x00810FE0 dtor, 0x00811E70 deleting dtor): the same
// class under a neutral opt-in name (PASS26 is row 0x00844BC0's). RTTI .?AVCEventReceivedItem@NEntityEvents@@, vtable 0x01272360 (slot 0 the deleting
// dtor 0x00811E70, slot 1 GetType 0x00811CE0, slots 2-4 CEventBase's OnAdd / GetLifeTime / IsReadyToDie). Spellings: ??0CEventReceivedItem@NEntityEvents@@QAE@AAVCThing@@0_N@Z
// (Ego_r 0x005260A0 + FableWin 0x01DC68F0), ??1CEventReceivedItem@NEntityEvents@@UAE@XZ (Ego_r 0x00807100 + FableWin 0x025A9250),
// ?GetType@CEventReceivedItem@NEntityEvents@@UBE?AW4EEventType@2@XZ (FableWin 0x01DC6990 only: one PDB set).
#include "engine/NEntityEvents_CEventHitBase.h"
#include "engine/CIntelligentPointer.h"
namespace NEntityEvents {
class CEventReceivedItem : public CEventBase {
public:
    CEventReceivedItem(CThing& thing_giving_item, CThing& item_received, bool kill_received_item);
#ifdef FABLE_RETAIL_NENTITYEVENTS_CEVENTRECEIVEDITEM_VIRTUALS
    // The class's own virtuals (vtable 0x01272360), for a row that emits the vtable (the ctor) or defines the dtor; needs a CEventBase branch of
    // NEntityEvents_CEventHitBase.h that declares EEventType and GetType in retail slot order (_CTCSHOTDEFINITIONBASE_COLLISION), as the CEventSoldItem twin.
    virtual ~CEventReceivedItem();                                                        // 0x00810FE0
    virtual EEventType GetType() const;                                                   // 0x00811CE0, slot 1
#endif
    CIntelligentPointer<CThing> ThingGivingItem;
    CIntelligentPointer<CThing> ItemReceived;
    bool KillReceivedItem;
};
}
FABLE_STATIC_ASSERT_AT(940,sizeof(NEntityEvents::CEventReceivedItem)==28);
#endif
#endif
