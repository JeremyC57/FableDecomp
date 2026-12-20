// Leaf: ??_GCEventPerformedSpecialAbility@NEntityEvents@@UAEPAXI@Z
// NEntityEvents::CEventPerformedSpecialAbility::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: the
//   implicit empty ~CEventPerformedSpecialAbility and the inline empty ~CEventBase leave only the CEventBase vtable store (0x0124F2C4), then
//   operator delete when bit 0 of the flags is set; returns this
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00811EF0, 31 bytes (speed form).
// Retail bytes:  test byte ptr [esp+4],1 ; push esi ; mov esi,ecx ; mov dword ptr [esi],offset CEventBase::`vftable' ; je K ; push esi ; call operator delete ; add esp,4 ; K: mov eax,esi ; pop esi ; ret 4
// Identity (LF12_EVTCTOR_1): slot 0 of the CEventPerformedSpecialAbility vftable 0x012723C0 (RTTI .?AVCEventPerformedSpecialAbility@NEntityEvents@@,
//   rebuild/manifest/rtti-vtables-full.tsv; slot 1 GetType 0x00811EE0; the ctor 0x008111F0 stores the table). Was the global stand-in
//   ??_GCEventBase@@UAEPAXI@Z (a row-local `struct CEventBase`); only 0x0057A502 is the CEventBase deleting destructor itself (vtable 0x0124F2C4).
// Name: Ego_d ??_GCEventPerformedSpecialAbility@NEntityEvents@@UAEPAXI@Z (egod_carved_names.tsv) + FableWin.pdb ??_E (0x025A9A50,
//   debug\tc_entity_events.obj); VC7.1 emits the body as ??_G with ??_E a weak alias (no array new in the unit), so the leaf is the defined ??_G.
#define FABLE_RETAIL_CEVENTKICKED_CANONICAL_BASE           // the canonical five-slot CEventBase with its inline empty destructor (Kicked.h, kit LF10_EVTBASE_1)
#include "engine/NEntityEvents_CEventPerformedSpecialAbility.h"

// VC7.1 emits a class's vtable (and the deleting destructor it names) in every unit that constructs the class; this helper is that use, nothing
//   more. It copies through the implicit (compiler-generated, inline) copy constructor, because the class's one declared constructor is out of
//   line (its own row). File-local: the landed scaffolding rows defined the external ?MakeOne@@YAPAXXZ strongly.
namespace {
void* MakeOne(const NEntityEvents::CEventPerformedSpecialAbility& event)
{
    return new NEntityEvents::CEventPerformedSpecialAbility(event);
}
}
