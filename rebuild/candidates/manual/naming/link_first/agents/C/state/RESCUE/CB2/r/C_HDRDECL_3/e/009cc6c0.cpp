// CBankFileEntryUpdateData::~CBankFileEntryUpdateData() -- bank-entry update record dtor: ClearInfo (free the info buffer, zero its size), then ~Filenames
// Leaf: ??1CBankFileEntryUpdateData@@AAE@XZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x009CC6C0 (ctor 0x009CC6A0 adjacent).
// Identity: Ego_r.pdb ??1CBankFileEntryUpdateData@@AAE@XZ (private); the retail record has no StateBlock member.
// Callees: ClearInfo 0x009CBEE0 inlined (delete[] InfoBuffer), CSmallVector<CCharString,8>::Clear 0x009D2110 through ~CSmallVector.
// Unit: the function stands in the file of CBankFile::CloseEntries 0x009CD850, which is included below (no code of its own).
#include "../src/compiled/00/9c/CBankFile_InternalClose_009cd850.cpp"
