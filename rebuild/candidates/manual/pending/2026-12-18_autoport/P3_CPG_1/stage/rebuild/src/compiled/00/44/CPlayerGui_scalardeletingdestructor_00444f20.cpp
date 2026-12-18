// CPlayerGui::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: CPlayerGui::~CPlayerGui() 0x0043A570, then operator delete
//   when bit 0 of flags is set; returns this
// Leaf: ??_GCPlayerGui@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00444F20, 30 bytes, thiscall, `ret 4`; vftable 0x0123177C slot 0 (rebuild/manifest/rtti-vtables.tsv; RTTI .?AVCPlayerGui@@).
// Identity: slot 0 of the class's retail vftable; ??_G is VC7.1's scalar deleting destructor (no vector form in retail, GOTCHAS NF424).
//   egor_pdb_names, fablewin_pdb_names lists it (one PDB name set, used as proven, owner 2026-11-30).
//   Was ?ScalarDeletingDestructor@CPlayerGui@@QAEPAXI@Z (a made-up stand-in).
// TU: VC7.1 emits ??_GCPlayerGui@@UAEPAXI@Z as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr or
//   destroys the class: the ??1 row 0x0043A570 (CPlayerGui_CPlayerGui_0043a570.cpp), included below with no code of its own (the 0x008E3700 / 0x00741370
//   precedent). Option S: one retail compiland.
#include "../src/compiled/00/43/CPlayerGui_CPlayerGui_0043a570.cpp"
