#pragma optimize("s",on)
// Leaf: ??_GCEventReceivedItemInInventory@NEntityEvents@@UAEPAXI@Z
// NEntityEvents::CEventReceivedItemInInventory::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: the implicit
//   empty ~CEventReceivedItemInInventory and the inline empty ~CEventBase leave only the CEventBase vtable store (0x0124F2C4), then operator delete when bit 0
//   of the flags is set; returns this
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005C0754, 29 bytes (size form).
// Identity (LF8_EVTGDEL_1): slot 0 of the CEventReceivedItemInInventory vftable 0x01253C8C (RTTI .?AVCEventReceivedItemInInventory@NEntityEvents@@, rebuild/manifest/rtti-vtables-full.tsv;
//   the body fills only that slot). Was the global stand-in ??_GCEventBase@@UAEPAXI@Z, a wrong landed name shared by 11 addresses; only 0x0057A502 is the
//   CEventBase deleting destructor itself (vtable 0x0124F2C4). The class name is the RTTI type descriptor's.
// Name: FableWin.pdb ??_G (0x023665A2) + Ego_d ??_E (egod_carved_names.tsv); VC7.1 emits the body as ??_G with ??_E
//   a weak alias (no array new in the unit), so the leaf is the defined ??_G (as 0x0057A502).
#define FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR
#include "engine/NEntityEvents_CEventCreatureCharging.h"   // NEntityEvents::CEventBase with its inline empty destructor (as 0x0057A502)
#pragma optimize("s", on)                  // the header's region ends with optimize("", on); the unit stays size-mode
// CEventReceivedItemInInventory has no shared header; RTTI gives its base (NEntityEvents::CEventBase). Members are not modelled (the deleting destructor
//   touches none: retail stores the base vtable and frees the object).
namespace NEntityEvents {
class CEventReceivedItemInInventory : public CEventBase {
public:
    virtual EEventType GetType() const;
};
}

// VC7.1 emits a class's vtable (and the deleting destructor it names) in every unit that uses it; this helper is that use, nothing more
//   (file-local: it was the external ?MakeOne@@YAPAXXZ that the landed scaffolding rows defined strongly).
namespace {
void* MakeOne()
{
    return new NEntityEvents::CEventReceivedItemInInventory;
}
}
