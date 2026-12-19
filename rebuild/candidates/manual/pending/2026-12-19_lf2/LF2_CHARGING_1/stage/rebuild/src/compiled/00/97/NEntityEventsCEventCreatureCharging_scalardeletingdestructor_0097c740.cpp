// NEntityEvents::CEventCreatureCharging::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the
//   inline empty ~CEventCreatureCharging and ~CEventBase reduce to storing the CEventBase vptr (0x0124F2C4), then operator delete when bit 0
//   of flags is set; returns this
// Leaf: ??_GCEventCreatureCharging@NEntityEvents@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0097C740, 31 bytes, thiscall `ret 4`; vftable 0x012989D4 slot 0 (RTTI .?AVCEventCreatureCharging@NEntityEvents@@).
// Identity: FableWin.pdb + Ego_d (egod_carved_names.tsv) spell the slot ??_ECEventCreatureCharging@NEntityEvents@@UAEPAXI@Z; VC7.1 emits the body as
//   ??_G with ??_E a weak alias of it (no array new in the TU), so the leaf is the defined ??_G (the form of the landed ??_G rows 0x00811E70 / 0x00811E90).
// TU: UpdateCombat 0x0097BDA0 constructs the event (the inline ctor stores the vptr), so it is the unit that emits this COMDAT; included below with no
//   code of its own (the NF422 ctor-owned thin-row pattern). It defines FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR (kit LF2_CHARGING_1): retail
//   calls no ~CEventCreatureCharging / ~CEventBase here, so both are inline and empty.
#include "../src/compiled/00/97/CAIStateGroupScorpionKing_UpdateCombat_0097bda0.cpp"
