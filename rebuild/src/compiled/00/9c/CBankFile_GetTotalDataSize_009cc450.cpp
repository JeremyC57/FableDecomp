// CBankFile::GetTotalDataSize() const -- sum of the data sizes of every live entry of the bank
// Leaf: ?GetTotalDataSize@CBankFile@@QBEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009CC450, 112 bytes, __fastcall, no arguments (CBankFile::GetUnusedSpace
// 0x009CC4C0 calls it).
// Callee: CPackedUIntArray::operator[] 0x00A629F0 (twice: the packed validity flags and the packed sizes).
// Layout: the retail CBankFile layout of the landed rows (EntryExists 0x009CC190, GetEntryDataSize 0x009CC240):
// engine/CBankFile.h is the PDB layout, every CArray there is 4 bytes larger, so from +0x38 on each member
// sits 0x10 lower -- Size +4, RuntimeData (1-based 12-byte records: DataSize +4, Valid +9) +0x20,
// PackedDataSize +0x48, PackedValid +0x68 (a packed array is in use when its Size word, +4, is non-zero).
// Shape: both landed accessors inlined in the loop over 0..Size-1: EntryExists (`index != 0`, strength-
// reduced to the record offset in ebx, then `index < Size` with the Size re-read every pass) and
// GetEntryDataSize; the packed validity result is normalised with `test ; setne`, the record's Valid byte
// is used as is.
// Stands in the file of 0x009CC350 (lib_bank_file.cpp).
#include "../src/compiled/00/9c/CBankFile_GetMaxEntryIndex_009cc350.cpp"
