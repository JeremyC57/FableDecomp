#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTSOLDITEM_H
#define FABLE_ENGINE_NENTITYEVENTS_CEVENTSOLDITEM_H
// NEntityEvents::CEventSoldItem (new, agent BEH34 2026-12-07; landing beh33 ruling 1: the shared header comes with the second row that
// needs the class, here the ctor 0x0084AF30 after 0x00849380): RTTI .?AVCEventSoldItem@NEntityEvents@@, vtable 0x01272378 (slot 0 the
// deleting dtor 0x00811E90, slot 1 GetType 0x00811CF0, slots 2-4 CEventBase's OnAdd / GetLifeTime / IsReadyToDie). Ego_r.pdb
// struct_layouts_egor.tsv: CEventBase (8 bytes), ThingBuyingItem +0x08, ItemSold +0x10, KillSoldItem +0x18, sizeof 0x1C (the
// CEventReceivedItem twin, NEntityEvents_CEventReceivedItem.h). Spellings: ??0CEventSoldItem@NEntityEvents@@QAE@AAVCThing@@0_N@Z
// (Ego_r 0x005261A0 + FableWin 0x01DDDA50), ??1CEventSoldItem@NEntityEvents@@UAE@XZ (Ego_r 0x00807160 + FableWin 0x025A93E0),
// ?GetType@CEventSoldItem@NEntityEvents@@UBE?AW4EEventType@2@XZ (FableWin 0x01DDDAF0 only: one PDB set). The parameter names are
// descriptive (the name sets keep none). Declarations only.
#include "engine/NEntityEvents_CEventHitBase.h"
#include "engine/CIntelligentPointer.h"
class CThing;
namespace NEntityEvents {
class CEventSoldItem : public CEventBase {
public:
    CEventSoldItem(CThing& thing_buying_item, CThing& item_sold, bool kill_sold_item);   // 0x0084AF30
#ifdef FABLE_RETAIL_NENTITYEVENTS_CEVENTSOLDITEM_VIRTUALS
    // The class's own virtuals (vtable 0x01272378); a row that emits the vtable (the ctor) needs them, so the slot list matches retail. Needs a CEventBase branch of NEntityEvents_CEventHitBase.h that declares EEventType and GetType in retail slot order (_CTCSHOTDEFINITIONBASE_COLLISION or _BASE_ORIGINAL_PASS26); like the CEventReceivedItem twin, the header expects CThing complete (CThing.h) for CIntelligentPointer<CThing>.
    virtual ~CEventSoldItem();                                                            // 0x00811040
    virtual EEventType GetType() const;                                                   // 0x00811CF0, slot 1
#endif
protected:
    CIntelligentPointer<CThing> ThingBuyingItem;             // +0x08
    CIntelligentPointer<CThing> ItemSold;                    // +0x10
    bool KillSoldItem;                                       // +0x18
};
}
FABLE_STATIC_ASSERT(sizeof(NEntityEvents::CEventSoldItem) == 28);
#endif
