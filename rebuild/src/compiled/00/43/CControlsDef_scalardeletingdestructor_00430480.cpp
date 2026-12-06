// CControlsDef::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the implicit ~CControlsDef
//   0x004304A0 called out of line, then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCControlsDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00430480, 30 bytes, thiscall, `ret 4`; slot 0 of vftable ??_7CControlsDef@@6B@ 0x01230E84.
// Name (agent DEF13, 2026-12-06, PRIORITY def14): FableWin.pdb ??_GCControlsDef@@UAEPAXI@Z (one PDB set: proven; Ego_r.pdb names the slot's
//   ??_ECControlsDef@@UAEPAXI@Z, VC7.1's weak alias of ??_G) and the retail RTTI vftable placement. Was the made-up member
//   ?ScalarDeletingDestructor@CControlsDef@@QAEPAXI@Z over a row-local stand-in class.
// Model: Option S thin row (the 0x004303F0 pattern) of the ported CControlsDef::Alloc 0x00432180 (same unit): its inlined ctor stores the vptr,
//   so the TU emits ??_7CControlsDef@@6B@ and this slot-0 ??_G as a pick-any COMDAT in retail's form (byte compare 0 diffs; ~CControlsDef is
//   compiler-generated in both PDBs and stays out of line, as retail's call to 0x004304A0).
#include "../src/compiled/00/43/CControlsDef_Alloc_00432180.cpp"
