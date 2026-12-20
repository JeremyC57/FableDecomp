// Leaf: ??_GCEventAttackedWithMeleeWeaponWithoutHittingAnything@NEntityEvents@@UAEPAXI@Z
// NEntityEvents::CEventAttackedWithMeleeWeaponWithoutHittingAnything::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: the implicit
//   empty ~CEventAttackedWithMeleeWeaponWithoutHittingAnything and the inline empty ~CEventBase leave only the CEventBase vtable store (0x0124F2C4), then operator delete when bit 0
//   of the flags is set; returns this
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0085A7B0, 31 bytes (speed form).
// Identity (LF8_EVTGDEL_1): slot 0 of the CEventAttackedWithMeleeWeaponWithoutHittingAnything vftable 0x01276484 (RTTI .?AVCEventAttackedWithMeleeWeaponWithoutHittingAnything@NEntityEvents@@, rebuild/manifest/rtti-vtables-full.tsv;
//   the body fills only that slot). Was the global stand-in ??_GCEventBase@@UAEPAXI@Z, a wrong landed name shared by 11 addresses; only 0x0057A502 is the
//   CEventBase deleting destructor itself (vtable 0x0124F2C4). The class name is the RTTI type descriptor's.
// Name: FableWin.pdb ??_E (0x0282AA90) + Ego_d ??_G (egod_carved_names.tsv); VC7.1 emits the body as ??_G with ??_E
//   a weak alias (no array new in the unit), so the leaf is the defined ??_G (as 0x0057A502).
#include "engine/NEntityEvents_CEventAttackedWithMeleeWeaponWithoutHittingAnything.h"     // the shared class model on the canonical CEventBase with its inline empty destructor (kit LF10_EVTBASE_1)

// VC7.1 emits a class's vtable (and the deleting destructor it names) in every unit that uses it; this helper is that use, nothing more
//   (file-local: it was the external ?MakeOne@@YAPAXXZ that the landed scaffolding rows defined strongly).
namespace {
void* MakeOne()
{
    return new NEntityEvents::CEventAttackedWithMeleeWeaponWithoutHittingAnything;
}
}
