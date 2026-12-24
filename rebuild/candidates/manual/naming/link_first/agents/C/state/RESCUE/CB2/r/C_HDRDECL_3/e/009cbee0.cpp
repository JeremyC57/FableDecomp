// CBankFileEntryUpdateData::ClearInfo() -- free the info buffer and set its size to zero
// Leaf: ?ClearInfo@CBankFileEntryUpdateData@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009CBEE0, 35 bytes (+ int3 padding).
// Callee: operator delete[] @ 0x00BFEB1C.
// Name: Ego_r.pdb 0x00B19C00 ?ClearInfo@CBankFileEntryUpdateData@@QAEXXZ, directly behind ReadInfo 0x00B19BC0 as here behind 0x009CBE90;
//   it frees InfoBuffer (+8) and clears InfoSize (+4), the members of that class.
// Unit: the function stands in the file of CBankFile::CloseEntries 0x009CD850, which is included below (no code of its own).
#include "../src/compiled/00/9c/CBankFile_InternalClose_009cd850.cpp"
