// CSubDefClassBase::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the inline
//   ~CSubDefClassBase / ~CDefClassBase / ~CDefPointeeBase (only the last vftable store survives: CDefPointeeBase's 0x01230BA0), the
//   out-of-line ~CResource 0x009FC550, then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCSubDefClassBase@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0044F620, 36 bytes, thiscall, `ret 4`; vftable 0x01231D54 slot 0 (RTTI .?AVCSubDefClassBase@@).
// Name (wfn4 F-WN3A-5): Ego_d carved names ??_GCSubDefClassBase@@UAEPAXI@Z (one PDB set); FableWin.pdb ??_ECSubDefClassBase@@UAEPAXI@Z,
//   the vftable slot spelling. Was ?ScalarDeletingDestructor@CSubDefClassBase@@QAEPAXI@Z on a row-local class that bound the
//   CDefPointeeBase vftable as the datum ?g_vtable@@3PAPAXA.
// TU: VC7.1 emits ??_GCSubDefClassBase@@UAEPAXI@Z as a pick-any COMDAT beside the vftable, only in a TU whose code stores the vptr (a
//   qualified destructor call does not: the store is dead). 0x0044C0C0 ??0CSubDefClassBase@@QAE@XZ stores vftable 0x01231D54, so this
//   function is produced by that translation unit, included below with no code of its own (the Option S thin-row form of 0x00453BA8).
#include "../src/compiled/00/44/CSubDefClassBase_CSubDefClassBase_0044c0c0.cpp"
