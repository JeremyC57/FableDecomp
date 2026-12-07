// NEntityEvents::CEventReceivedItem::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: ~CEventReceivedItem (0x00810FE0), then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCEventReceivedItem@NEntityEvents@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00811E70, 30 bytes, thiscall `ret 4`; vftable 0x01272360 slot 0 (RTTI .?AVCEventReceivedItem@NEntityEvents@@).
// Respell (agent BEH35, 2026-12-07; the twin of 0x00811E90): was the made-up __fastcall ?CEventReceivedItem_scalar_deleting_destructor@@YIPAXPAUCEventReceivedItem@@HI@Z
//   with a row-local dtor stand-in. Ego_r.pdb 0x00526100 and FableWin.pdb 0x01DC69C0 spell the slot ??_ECEventReceivedItem@NEntityEvents@@UAEPAXI@Z: VC7.1
//   emits the body as ??_G with ??_E a weak alias of it (no array new in the TU), so the leaf is the defined ??_G, the form of the landed ??_G rows whose
//   PDB sets give ??_E (0x0069EED0, 0x0084B150, 0x0084B3E0; the tracker counts them agree_pdb).
// TU: the ctor 0x0084AE80 ??0CEventReceivedItem@NEntityEvents@@QAE@AAVCThing@@0_N@Z (this run, NEntityEvents_CEventReceivedItem.h _VIRTUALS) stores the vptr,
//   so it is the unit that emits this COMDAT; included below with no code of its own (the NF422 ctor-owned thin-row pattern).
#include "../src/compiled/00/84/NEntityEventsCEventReceivedItem_CEventReceivedItem_0084ae80.cpp"
