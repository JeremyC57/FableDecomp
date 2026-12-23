// CLocalDetailPrimitiveMesh::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: ~CLocalDetailPrimitiveMesh 0x00BDFD80, then the class's operator delete
//   when bit 0 of flags is set; returns this
// Leaf: ??_GCLocalDetailPrimitiveMesh@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BDFD60, 30 bytes, thiscall `ret 4`; slot 0 of the class table 0x012A7E04 (RTTI .?AVCLocalDetailPrimitiveMesh@@); FableWin.pdb has the name.
// Callee: operator delete(void*, CMovableResource*) 0x00BF9920 with a null owner (`xor edx,edx`): the class's one-parameter operator delete is inline and passes it on.
// TU: VC7.1 emits this function beside the class table, in the unit of the constructor 0x00BDFB50, included below with no code of its own (thin row).
//   Was a free function ?CLocalDetailPrimitiveMesh_scalar_deleting_destructor@@YIPAXPAUCLocalDetailPrimitiveMesh@@HI@Z.
#include "../src/compiled/00/bd/CLocalDetailPrimitiveMesh_CLocalDetailPrimitiveMesh_00bdfb50.cpp"
