// Leaf: ??_GCEventKicked@NEntityEvents@@UAEPAXI@Z
// NEntityEvents::CEventKicked::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: the implicit
//   empty ~CEventKicked and the inline empty ~CEventBase leave only the CEventBase vtable store (0x0124F2C4), then operator delete when bit 0
//   of the flags is set; returns this
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0087FEA0, 31 bytes (speed form).
// Retail bytes:  test byte ptr [esp+4],1 ; push esi ; mov esi,ecx ; mov dword ptr [esi],offset CEventBase::`vftable' ; je K ; push esi ; call operator delete ; add esp,4 ; K: mov eax,esi ; pop esi ; ret 4
// Identity (LF10_EVTBASE_1): slot 0 of the CEventKicked vftable 0x01277B5C (RTTI .?AVCEventKicked@NEntityEvents@@, rebuild/manifest/rtti-vtables-full.tsv;
//   slot 1 GetType 0x0087E760). Was the global stand-in ??_GCEventBase@@UAEPAXI@Z (a row-local `struct CEventBase`), a wrong landed name shared by
//   11 addresses; only 0x0057A502 is the CEventBase deleting destructor itself (vtable 0x0124F2C4). The class name is the RTTI type descriptor's.
// Name: ??_GCEventKicked@NEntityEvents@@UAEPAXI@Z / ??_E (PDB name sets: Ego_r.pdb / FableWin.pdb / Ego_d); VC7.1 emits the body as ??_G with ??_E a
//   weak alias (no array new in the unit), so the leaf is the defined ??_G (as 0x0057A502).
#define FABLE_RETAIL_CEVENTKICKED_CANONICAL_BASE           // the canonical five-slot CEventBase with its inline empty destructor (kit LF10_EVTBASE_1)
#include "engine/NEntityEvents_CEventKicked.h"

// VC7.1 emits a class's vtable (and the deleting destructor it names) in every unit that uses it; this helper is that use, nothing more
//   (file-local: the landed scaffolding rows defined the external ?MakeOne@@YAPAXXZ strongly).
namespace {
void* MakeOne()
{
    return new NEntityEvents::CEventKicked;
}
}
