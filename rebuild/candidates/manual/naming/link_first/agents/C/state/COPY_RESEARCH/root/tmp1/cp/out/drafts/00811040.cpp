// NEntityEvents::CEventSoldItem::~CEventSoldItem() -- when the event is to kill the sold item (KillSoldItem +0x18) and the item (ItemSold +0x10) is alive, kill it; then the two intelligent pointers and the inline CEventBase destructor
// Leaf: ??1CEventSoldItem@NEntityEvents@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00811040, length 88 bytes. Ego_r.pdb 0x00807160 + FableWin.pdb 0x025A93E0
//   ??1CEventSoldItem@NEntityEvents@@UAE@XZ (virtual; slot 0 of vtable 0x01272378 is its deleting dtor 0x00811E90).
// Port + respell (agent BEH35, 2026-12-07): was ??1CEventSoldItem@NEntityEvents@@QAE@XZ on a row-local CEventBase / CBaseIntelligentPointer /
//   CThing_00811040 model (non-virtual); now engine/NEntityEvents_CEventSoldItem.h (`_VIRTUALS`: the virtual dtor) on NEntityEvents_CEventHitBase.h
//   (CEventBase under the established FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION branch: the inline empty virtual dtor, retail slot order), the
//   retail CIntelligentPointer.h, CThing.h (Kill(bool) 0x004C9B80, IsDead +0x91 bit 0) and ThingAlive.h (IS_THING_ALIVE, two GetPItem calls).
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50 (three times), CThing::Kill 0x004C9B80, ~CBaseIntelligentPointer 0x00A01C10 twice.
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
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTSOLDITEM_VIRTUALS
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
#include "engine/NEntityEvents_CEventSoldItem.h"

NEntityEvents::CEventSoldItem::~CEventSoldItem()
{
    if (KillSoldItem && IS_THING_ALIVE(ItemSold))
        ItemSold->Kill(false);
}
