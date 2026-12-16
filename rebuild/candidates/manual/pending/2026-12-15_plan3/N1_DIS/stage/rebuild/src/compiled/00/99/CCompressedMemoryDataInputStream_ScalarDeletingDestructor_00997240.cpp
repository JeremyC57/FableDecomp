// CCompressedMemoryDataInputStream::`scalar deleting destructor'(unsigned int) -- the destructor @ 0x00995DF0 inlined, then operator delete on bit 0
// Leaf: ??_GCCompressedMemoryDataInputStream@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00997240, 73 bytes; slot 0 of the CCompressedMemoryDataInputStream vtable 0x0129A758.
// Identity: two spellings of one alias pair: Ego_r.pdb (Release proc 119, 75 bytes) and FableWin.pdb (Debug proc 100) spell the vftable-slot alias
//   ??_ECCompressedMemoryDataInputStream@@UAEPAXI@Z, Ego_d spells ??_GCCompressedMemoryDataInputStream@@UAEPAXI@Z; the ??_G leaf follows
//   the landed precedent (GOTCHAS NF424 / 504), as 0x00996ED0. Kit N1_DIS respelt it from ??_GCCompressedMemoryDataInputStream_Retail@@UAEPAXI@Z.
// TU: Option S thin row of 0x00993B50 CDataInputStream::CDataInputStream(const unsigned char*, long, long), the lib_data_stream unit
//   (kit N1_DIS), which emits it as the pick-any COMDAT retail kept here (the destructor above inlined); the row's MakeOne scaffolding is gone. Included below with no code of its own.
#include "../src/compiled/00/99/CDataInputStream_CDataInputStream_00993b50.cpp"
