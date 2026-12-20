// Leaf: ??_GCEventApologyReceived@NEntityEvents@@UAEPAXI@Z
// NEntityEvents::CEventApologyReceived::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: the implicit
//   empty ~CEventApologyReceived and the inline empty ~CEventBase leave only the CEventBase vtable store (0x0124F2C4), then operator delete when bit 0
//   of the flags is set; returns this
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007B3E50, 31 bytes (speed form).
// Identity (LF8_EVTGDEL_1): slot 0 of the CEventApologyReceived vftable 0x0126D7D4 (RTTI .?AVCEventApologyReceived@NEntityEvents@@, rebuild/manifest/rtti-vtables-full.tsv;
//   the body fills only that slot). Was the global stand-in ??_GCEventBase@@UAEPAXI@Z, a wrong landed name shared by 11 addresses; only 0x0057A502 is the
//   CEventBase deleting destructor itself (vtable 0x0124F2C4). The class name is the RTTI type descriptor's.
// Name: FableWin.pdb ??_G (0x026DD3C0) + Ego_d ??_E (egod_carved_names.tsv); VC7.1 emits the body as ??_G with ??_E
//   a weak alias (no array new in the unit), so the leaf is the defined ??_G (as 0x0057A502).
#define FABLE_RETAIL_CINTELLIGENTPOINTER                 // the member models CEventExpressionPerformedTo (the Apology header's include) needs
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR
#include "engine/NEntityEvents_CEventCreatureCharging.h"   // NEntityEvents::CEventBase with its inline empty destructor (as 0x0057A502)
#define FABLE_RETAIL_CEVENTAPOLOGYRECEIVED_GETTYPE_DECL     // GetType out of line (strong home 0x007B2910): no pick-any copy here (kit LF10_EVTBASE_1)
#include "engine/NEntityEvents_CEventApologyReceived.h"

// VC7.1 emits a class's vtable (and the deleting destructor it names) in every unit that uses it; this helper is that use, nothing more
//   (file-local: it was the external ?MakeOne@@YAPAXXZ that the landed scaffolding rows defined strongly).
namespace {
void* MakeOne()
{
    return new NEntityEvents::CEventApologyReceived(false);
}
}
