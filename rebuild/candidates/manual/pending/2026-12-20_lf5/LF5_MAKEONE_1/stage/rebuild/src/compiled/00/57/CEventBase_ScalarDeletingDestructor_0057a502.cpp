// NEntityEvents::CEventBase::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor of the empty
//   inline virtual ~CEventBase(): restore the CEventBase vtable 0x0124F2C4, free the object when bit 0 of flags is set, return this
// Leaf: ??_GCEventBase@NEntityEvents@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057A502, 29 bytes, thiscall `ret 4`; size-mode unit (`call operator delete ; pop ecx`).
//   Slot 0 of the CEventBase vtable 0x0124F2C4 (RTTI .?AVCEventBase@NEntityEvents@@).
// Identity: FableWin.pdb + Ego_d (egod_carved_names.tsv) name the slot ??_ECEventBase@NEntityEvents@@UAEPAXI@Z and the table
//   ??_7CEventBase@NEntityEvents@@6B@; VC7.1 emits the body as ??_G with ??_E a weak alias (no array new in the unit), so the leaf is
//   the defined ??_G. Respell (kit LF2_CHARGING_1): was the global stand-in ??_GCEventBase@@UAEPAXI@Z on a row-local `struct CEventBase`;
//   now NEntityEvents::CEventBase of engine/NEntityEvents_CEventCreatureCharging.h.
// Byte twins: retail keeps three size-mode copies of this body (0x0057A502, 0x0057F36F, 0x005C0754); this row is the one the vtable names.
// Inline-budget: size unit; FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR gives the inline empty ~CEventBase, and its class-scoped
//   optimize("s") region (row device, not retail; see the header) is where VC7.1 takes this body's mode from.
#pragma optimize("s", on)
#define FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR
#include "engine/NEntityEvents_CEventCreatureCharging.h"
#pragma optimize("s", on)                  // the header's region ends with optimize("", on); the unit stays size-mode

// VC7.1 emits a class's vtable (and the deleting destructor it names) in every unit that uses it; this helper is that use, nothing more.
// CEventBase is abstract (retail slot 1 is _purecall), so the helper builds a derived event of the same header: its deleting destructor
// expands the inline empty destructors, whose CEventBase vptr store needs ??_7CEventBase and so this body (as before the respell, where
// the helper built a stand-in CEventBase).
// LF5 (link-first, LF5_MAKEONE_1): MakeOne is file-local (anonymous namespace). It was an external ?MakeOne@@YAPAXXZ that 204 landed rows
//   defined strongly (group-1 collision, LNK2005); the object is unchanged but for that helper's name (objeq under the ?A0x rename).
namespace {
void* MakeOne()
{
    return new NEntityEvents::CEventCreatureCharging;
}
}
