// CGridFractionVisitor::~CGridFractionVisitor() -- the compiler-generated virtual destructor: re-installs the table 0x012B4160 of its base CResourceWorldVisitor
// Leaf: ??1CGridFractionVisitor@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C37400, thiscall; called by the scalar deleting destructor 0x00C37410 (slot 1 of
//   vftable 0x012B51E0).
// Identity (descriptive, style): libpk has no PDB or RTTI; class from the shared libpk/CGridCursorOwners.h (C32X s4ai
//   respell; was the local stand-in T::~T).
// TU: VC7.1 emits the implicit ??1 / ??_G pair as pick-any COMDATs beside the vtable, only in a TU whose code stores the
//   vptr. 0x00C36D80 ??0CGridFractionVisitor@@QAE@PAUCVector3@@@Z stores vftable 0x012B51E0, so this function is produced by that translation unit, included
//   below with no code of its own (the nf251 / Option S thin-row pattern). That unit is the grid cursor's /EHsc file (its
//   same-TU ctor bodies sit in the /EHsc owners 0x00C36FB0 / 0x00C37000): ??_G matches retail (30 bytes, destructor called
//   out of line) only under /EHsc.
#include "../src/compiled/00/c3/CVtable012b51e0_CVtable012b51e0_00c36d80.cpp"
