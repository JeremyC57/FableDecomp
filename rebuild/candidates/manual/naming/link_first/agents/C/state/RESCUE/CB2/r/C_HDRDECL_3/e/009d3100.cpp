// CBankFileEntryUpdateData::`scalar deleting destructor'(unsigned int) -- the destructor, expanded, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCBankFileEntryUpdateData@@AAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009D3100, 63 bytes, thiscall, `ret 4`.
// Callees: operator delete[] 0x00BFEB1C, CSmallVector<CCharString,8>::Clear 0x009D2110, operator delete 0x00BFE9BC.
// Name: FableWin.pdb ??_GCBankFileEntryUpdateData@@AAEPAXI@Z (one PDB); the body is that of ~CBankFileEntryUpdateData 0x009CC6C0.
// Unit: the compiler makes this function where CBankFile deletes a record; retail expands it there and nothing calls it. The file of
//   CBankFile::CloseEntries 0x009CD850 is included below (no code of its own).
#include "../src/compiled/00/9c/CBankFile_InternalClose_009cd850.cpp"
