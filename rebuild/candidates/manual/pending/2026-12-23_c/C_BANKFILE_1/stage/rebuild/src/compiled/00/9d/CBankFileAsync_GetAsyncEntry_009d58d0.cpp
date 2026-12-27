// CBankFileAsync::GetAsyncEntry(unsigned long index) -- a new entry object for one entry of the bank, in a counted pointer
// Leaf: ?GetAsyncEntry@CBankFileAsync@@QAE?AV?$CCountedPointer@VCBankFileAsyncEntry@@@@K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009D58D0, 152 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: operator new 0x00BFEA1A, CBaseClassNonCopyable's constructor 0x0099A2F0, CBankFile::GetEntryDataSize 0x009CC240, CBankFile::Align 0x009CBB90 (the entry's constructor
//   0x009D5260 is expanded), operator delete 0x00BFE9BC; the counted pointer keeps the address of its DeleteData 0x009D6A60.
// Unit: the text is in the row of the constructor 0x009D5260, which this function has expanded: both stood in one source file.
#include "../src/compiled/00/9d/CBankFileAsyncEntry_CBankFileAsyncEntry_009d5260.cpp"
