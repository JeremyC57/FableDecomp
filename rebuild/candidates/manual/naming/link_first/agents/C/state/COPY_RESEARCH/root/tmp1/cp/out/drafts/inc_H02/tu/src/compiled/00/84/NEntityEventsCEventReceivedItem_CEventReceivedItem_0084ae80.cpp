// NEntityEvents::CEventReceivedItem::CEventReceivedItem(CThing& thing_giving_item, CThing& item_received, bool kill_received_item) -- the event's base (WorldFrame 0), the giver and the item as intelligent pointers (set in member order), the kill flag
// Leaf: ??0CEventReceivedItem@NEntityEvents@@QAE@AAVCThing@@0_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0084AE80, 87 bytes, `ret 0Ch`. Ego_r.pdb 0x005260A0 + FableWin.pdb 0x01DC68F0; bound by 0x00844BC0
//   CCreatureAction_GiveItemToThing::PerformAction (engine/NEntityEvents_CEventReceivedItem.h, FABLE_RETAIL_GIVE_ITEM_ACTION_PASS26).
// Port + respell (agent BEH35, 2026-12-07; the BEH34 uES recipe for the CEventSoldItem twin 0x0084AF30): was the stand-in
//   ??0CEventReceivedItem@NEntityEvents@@QAE@PAX0_N@Z on a row-local `__declspec(novtable)` CEventBase and void* intelligent pointers; now
//   engine/NEntityEvents_CEventReceivedItem.h (add-only neutral FABLE_RETAIL_NENTITYEVENTS_CEVENTRECEIVEDITEM + _VIRTUALS) on NEntityEvents_CEventHitBase.h
//   (CEventBase under FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION: the inline WorldFrame(0) ctor and empty virtual dtor in retail slot order),
//   CIntelligentPointer.h (ctor 0x00A01B10, SetPItem 0x00A01B90, vtable 0x01238C6C) and CThing.h.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTRECEIVEDITEM
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTRECEIVEDITEM_VIRTUALS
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
#include "engine/NEntityEvents_CEventReceivedItem.h"

NEntityEvents::CEventReceivedItem::CEventReceivedItem(CThing& thing_giving_item, CThing& item_received, bool kill_received_item)
    : ThingGivingItem(&thing_giving_item)
    , ItemReceived(&item_received)
    , KillReceivedItem(kill_received_item)
{
}
