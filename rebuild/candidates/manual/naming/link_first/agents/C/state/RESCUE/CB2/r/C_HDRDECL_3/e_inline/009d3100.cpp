// CBankFileEntryUpdateData::`scalar deleting destructor'(unsigned int) -- the destructor, expanded, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCBankFileEntryUpdateData@@AAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009D3100, 63 bytes, thiscall, `ret 4`.
// Callees: operator delete[] 0x00BFEB1C, CSmallVector<CCharString,8>::Clear 0x009D2110, operator delete 0x00BFE9BC.
// Name: FableWin.pdb ??_GCBankFileEntryUpdateData@@AAEPAXI@Z (one PDB); the body is that of ~CBankFileEntryUpdateData 0x009CC6C0.
// Unit: the compiler makes this function where CBankFile deletes a record; nothing calls it, retail expands it there.
//   No code of its own: the source of 0x009CD3C0 is included below.
#include "../src/compiled/00/9c/CBankFile_DeleteEntry_009cd3c0.cpp"
