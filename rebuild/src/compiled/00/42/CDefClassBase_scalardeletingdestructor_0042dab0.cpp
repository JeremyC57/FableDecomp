// CDefClassBase::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the inline ~CDefClassBase
//   and ~CDefPointeeBase (only the last vftable store survives: CDefPointeeBase's 0x01230BA0), the out-of-line ~CResource 0x009FC550, then
//   operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCDefClassBase@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0042DAB0, 36 bytes, thiscall, `ret 4`; vftable 0x01230BCC slot 0 (RTTI .?AVCDefClassBase@@).
// Name (wfn4 F-WN3A-5): Ego_r.pdb + FableWin.pdb ??_GCDefClassBase@@UAEPAXI@Z. Was ?ScalarDeletingDestructor@CDefClassBase@@QAEPAXI@Z
//   on a row-local class that bound the CDefPointeeBase vftable as the datum ?g_vtable@@3PAPAXA.
// TU: VC7.1 emits ??_GCDefClassBase@@UAEPAXI@Z as a pick-any COMDAT beside the vftable, only in a TU whose code stores the vptr (a
//   qualified ~CDefClassBase() call does not: the CDefClassBase store is dead under CDefPointeeBase's and the vftable is never
//   referenced). The landed 0x0042D9E0 ??0CDefClassBase@@AAE@XZ (engine/CDefClassBase.h, FABLE_RETAIL_DEF_CLASS_BASE_CTORS) stores
//   vftable 0x01230BCC, so this function is produced by that translation unit, included below with no code of its own (the Option S
//   thin-row form of 0x00453BA8 / the nf251 0x00B2AB10 pattern).
#include "../src/compiled/00/42/CDefClassBase_CDefClassBase_0042d9e0.cpp"
