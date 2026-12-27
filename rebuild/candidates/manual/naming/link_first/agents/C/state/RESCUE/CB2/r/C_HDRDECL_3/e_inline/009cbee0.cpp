// CBankFileEntryUpdateData::ClearInfo() -- free the info buffer and set its size to zero
// Leaf: ?ClearInfo@CBankFileEntryUpdateData@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009CBEE0, 35 bytes (+ int3 padding).
// Callee: operator delete[] @ 0x00BFEB1C.
// Name: Ego_r.pdb 0x00B19C00 ?ClearInfo@CBankFileEntryUpdateData@@QAEXXZ, directly behind ReadInfo 0x00B19BC0 as here behind 0x009CBE90;
//   it frees InfoBuffer (+8) and clears InfoSize (+4), the members of that class.
// Unit: ClearInfo is inline in the class (engine/CBankFileEntryUpdateData.h); retail expands it in the destructor and keeps this copy.
//   No code of its own: the source of 0x009CD3C0 is included below.
#include "../src/compiled/00/9c/CBankFile_DeleteEntry_009cd3c0.cpp"
