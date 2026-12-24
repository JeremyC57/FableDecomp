// C3DMesh2::`scalar deleting destructor'(unsigned int) -- run the destructor, then free the object when flag bit 0 is set
// Leaf: ??_GC3DMesh2@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A8D700, 30 bytes, thiscall, `ret 4`.
// Identity (proven, chunk c671): slot 0 of vtable 0x0129DEF0 (RTTI C3DMesh2); scalar-deleting body (`test [esp+8],1` only); the PDB sets list ??_EC3DMesh2@@UAEPAXI@Z (the donor build's vector form) -- confirm the spelling at landing.
// Callees: C3DMesh2::~C3DMesh2 0x00A895F0 (??1C3DMesh2@@UAE@XZ), operator delete 0x00BFE9BC.
// Option S thin row: the row of the constructor 0x00A89190, ??0C3DMesh2@@QAE@XZ, stores the class's table, so VC7.1 makes this function there as a
//   pick-any COMDAT, with retail's bytes; it is included below with no code of its own. The row defined that constructor a second time before, with an
//   empty body, only to make the compiler write the table.
#include "../src/compiled/00/a8/C3DMesh2_C3DMesh2_00a89190.cpp"
