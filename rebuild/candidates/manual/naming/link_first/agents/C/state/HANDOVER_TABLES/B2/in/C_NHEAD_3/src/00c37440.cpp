// CMaxValueVisitor::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: ~CMaxValueVisitor 0x00C37430, then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCMaxValueVisitor@@UAEPAXI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C37440, thiscall, `ret 4`; slot 1 of vftable 0x012B51E8.
// Identity (descriptive, style): libpk has no PDB or RTTI; class, over CResourceWorldVisitor, from the shared libpk/CGridCursorOwners.h (C32X s4ai
//   respell; was CLandscapeBackgroundPatch_vector_deleting_destructor, a propagated label).
// TU: VC7.1 emits the implicit ??1 / ??_G pair as pick-any COMDATs beside the vtable, only in a TU whose code stores the
//   vptr. 0x00C36DA0 ??0CMaxValueVisitor@@QAE@XZ stores vftable 0x012B51E8, so this function is produced by that translation unit, included
//   below with no code of its own (the nf251 / Option S thin-row pattern). That unit is the grid cursor's /EHsc file (its
//   same-TU ctor bodies sit in the /EHsc owners 0x00C36FB0 / 0x00C37000): ??_G matches retail (30 bytes, destructor called
//   out of line) only under /EHsc.
#include "../src/compiled/00/c3/CMaxValueVisitor_CMaxValueVisitor_00c36da0.cpp"
