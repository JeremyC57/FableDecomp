// Leaf: ??_GCEventKillLocked@NEntityEvents@@UAEPAXI@Z
// NEntityEvents::CEventKillLocked::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: the implicit
//   ~CEventKillLocked destroys the PKiller member (CIntelligentPointer<const CThing>: ~CBaseIntelligentPointer, out of line @ 0x00A01C10), the inline empty
//   ~CEventBase stores the CEventBase vtable (0x0124F2C4), then operator delete when bit 0 of the flags is set; returns this
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0087FF30, 39 bytes (speed form).
// Retail bytes:  push esi ; mov esi,ecx ; lea ecx,[esi+0x8] ; call ~CBaseIntelligentPointer ; test byte ptr [esp+8],1 ; mov dword ptr [esi],offset CEventBase::`vftable' ; je K ; push esi ; call operator delete ; add esp,4 ; K: mov eax,esi ; pop esi ; ret 4
// Identity (LF12_EVTGDEL_2): slot 0 of the CEventKillLocked vftable 0x01277CA8 (RTTI .?AVCEventKillLocked@NEntityEvents@@,
//   rebuild/manifest/rtti-vtables-full.tsv; slot 1 GetType 0x0087FF10). Was the global CEventBase stand-in and its made-up derived model (row-local
//   structs, which also defined global copies of the stand-in's vtable, destructor and deleting destructor, and strong made-up create / destroy
//   scaffolding functions); only 0x0057A502 is the CEventBase deleting destructor itself.
// Name: FableWin.pdb ??_GCEventKillLocked@NEntityEvents@@UAEPAXI@Z (0x028794F0, debug\combat_action_stealth.obj) + Ego_d ??_G (egod_carved_names.tsv);
//   VC7.1 emits the body as ??_G with ??_E a weak alias (no array new in the unit), so the leaf is the defined ??_G (as 0x0057A502).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_OUTOFLINE   // the intelligent pointer's copy constructor is out of line in retail (header opt-in)
#define FABLE_RETAIL_CEVENTKILLLOCKED_CANONICAL_BASE   // the canonical five-slot CEventBase with its inline empty destructor (kit LF12_EVTGDEL_2)
#include "engine/NEntityEvents_CEventKillLocked.h"

// VC7.1 emits a class's vtable (and the deleting destructor it names) in every unit that constructs the class; this helper is that use, nothing
//   more. It copies through the implicit (compiler-generated, inline) copy constructor, because the class's one declared constructor is out of
//   line (its own row). File-local: the landed scaffolding defined its made-up create / destroy functions strongly.
namespace {
void* MakeOne(const NEntityEvents::CEventKillLocked& event)
{
    return new NEntityEvents::CEventKillLocked(event);
}
}
