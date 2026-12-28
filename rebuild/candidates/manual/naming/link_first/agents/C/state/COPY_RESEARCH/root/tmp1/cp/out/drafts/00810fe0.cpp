// NEntityEvents::CEventReceivedItem::~CEventReceivedItem() -- when the event is to kill the received item (KillReceivedItem +0x18) and the item (ItemReceived +0x10) is alive, kill it; then the two intelligent pointers and the inline CEventBase destructor
// Leaf: ??1CEventReceivedItem@NEntityEvents@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00810FE0, length 88 bytes. Ego_r.pdb 0x00807100 + FableWin.pdb 0x025A9250
//   ??1CEventReceivedItem@NEntityEvents@@UAE@XZ (virtual; slot 0 of vtable 0x01272360 is its deleting dtor 0x00811E70).
// Port + respell (agent BEH35, 2026-12-07; the twin of 0x00811040 ~CEventSoldItem): was ??1CEventReceivedItem@NEntityEvents@@QAE@XZ on a row-local
//   non-virtual model; now engine/NEntityEvents_CEventReceivedItem.h (_VIRTUALS) on NEntityEvents_CEventHitBase.h (COLLISION CEventBase),
//   CIntelligentPointer.h, CThing.h (Kill(bool) 0x004C9B80) and ThingAlive.h (IS_THING_ALIVE).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTRECEIVEDITEM
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTRECEIVEDITEM_VIRTUALS
#define FABLE_RETAIL_IS_THING_ALIVE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/ThingAlive.h"
// ??_GCEventBase 0x0057A502 is size code in Fable.exe: its class is read in size mode, ahead of the event's own header.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
#include "engine/NEntityEvents_CEventHitBase.h"
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#include "engine/NEntityEvents_CEventReceivedItem.h"

NEntityEvents::CEventReceivedItem::~CEventReceivedItem()
{
    if (KillReceivedItem && IS_THING_ALIVE(ItemReceived))
        ItemReceived->Kill(false);
}
