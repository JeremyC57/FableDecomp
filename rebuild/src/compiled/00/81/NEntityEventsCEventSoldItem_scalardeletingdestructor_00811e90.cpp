// NEntityEvents::CEventSoldItem::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: ~CEventSoldItem (0x00811040), then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCEventSoldItem@NEntityEvents@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00811E90, 30 bytes, thiscall `ret 4`; vftable 0x01272378 slot 0 (RTTI .?AVCEventSoldItem@NEntityEvents@@).
// Respell (agent BEH35, 2026-12-07): was the stand-in ?ScalarDeletingDestructor@CEventSoldItem@@QAEPAXI@Z (a row-local struct). Name: Ego_r.pdb 0x00526210
//   ??_GCEventSoldItem@NEntityEvents@@UAEPAXI@Z; FableWin.pdb 0x01DDDB20 spells the slot ??_E (VC7.1 emits ??_G with a weak ??_E alias beside the
//   vtable, as the ctor TU below does; the 2,041 landed ??_G rows use the ??_G leaf).
// TU: VC7.1 emits ??_G as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr: the ctor 0x0084AF30
//   ??0CEventSoldItem@NEntityEvents@@QAE@AAVCThing@@0_N@Z (BEH34 uES, NEntityEvents_CEventSoldItem.h _VIRTUALS) is that unit, included below with no code
//   of its own (the NF422 ctor-owned thin-row pattern, e.g. 0x0069EED0 / 0x0084B3E0).
#include "../src/compiled/00/84/NEntityEventsCEventSoldItem_CEventSoldItem_0084af30.cpp"
