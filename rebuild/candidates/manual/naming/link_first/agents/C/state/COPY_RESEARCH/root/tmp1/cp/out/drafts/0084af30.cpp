// NEntityEvents::CEventSoldItem::CEventSoldItem(CThing&, CThing&, bool) -- the event base (WorldFrame 0), this class's vtable, the two
//   intelligent pointers ThingBuyingItem (+0x08) / ItemSold (+0x10) set to the buyer and the item, KillSoldItem (+0x18)
// Leaf: ??0CEventSoldItem@NEntityEvents@@QAE@AAVCThing@@0_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0084AF30, 87 bytes: `mov [esi+4],0` (CEventBase::WorldFrame) before the vtable store 0x01272378, then
//   per pointer CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10, the CIntelligentPointer<CThing> vtable 0x01238C6C and
//   CBaseIntelligentPointer::SetPItem 0x00A01B90 (each address formed with `lea edi`); the byte loaded into dl last; `ret 0Ch`.
// Identity (two sources): Ego_r.pdb 0x005261A0 / FableWin.pdb 0x01DDDA50 ??0CEventSoldItem@NEntityEvents@@QAE@AAVCThing@@0_N@Z; the
//   landed binder 0x00849380 already calls it so (reloc_bindings); vtable 0x01272378 = NEntityEvents::CEventSoldItem (RTTI).
// Name fix (agent BEH34 2026-12-07): was the stand-in `??0CEventSoldItem@NEntityEvents@@QAE@PAX0_N@Z` (void* parameters) over row-local
//   models; now the shared headers: the new engine/NEntityEvents_CEventSoldItem.h (landing beh33 ruling 1: the header comes with the
//   second row that needs the class), NEntityEvents_CEventHitBase.h's CEventBase under the existing `_CTCSHOTDEFINITIONBASE_COLLISION`
//   opt-in (the inline `WorldFrame(0)` ctor and the inline empty virtual dtor, in retail slot order: the CEventBase ??_G COMDAT this TU
//   emits then equals retail 0x0057A502, which inlines the dtor) and CIntelligentPointer.h.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTSOLDITEM_VIRTUALS
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#ifdef _MSC_VER
#pragma optimize("s", on)      // 0x0057A502: ??_GCEventBase is size code (30 bytes); VC7.1 gives ??_G the mode at the class definition
#endif
#include "engine/NEntityEvents_CEventHitBase.h"
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#include "engine/NEntityEvents_CEventSoldItem.h"

NEntityEvents::CEventSoldItem::CEventSoldItem(CThing& thing_buying_item, CThing& item_sold, bool kill_sold_item)
    : ThingBuyingItem(&thing_buying_item)
    , ItemSold(&item_sold)
    , KillSoldItem(kill_sold_item)
{
}
