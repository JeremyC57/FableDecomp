// std::vector<CBankFileDataTypeCount>::vector(size_type n) -- STLport vector(n): the three pointers nulled, n elements allocated
//   (none for zero), finish / end-of-storage set, then every element value-initialised
// Leaf: ??0?$vector@VCBankFileDataTypeCount@@V?$allocator@VCBankFileDataTypeCount@@@std@@@std@@QAE@I@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D2AF0, length 94 bytes.
// Identity (FableWin.pdb ??0?$vector@VCBankFileDataTypeCount@@V?$allocator@VCBankFileDataTypeCount@@@std@@@std@@QAE@I@Z): its
//   caller CBankFile::ReadEntryList 0x009CFBC0 spells it and emits the same pick-any copy. Callee: malloc 0x00BFEA0E.
// Shape: STLport 4.6 _Vector_base(n, allocator_type()) + uninitialized_fill_n(start, n, T()) from stlport/fable_containers.h over
//   the 8-byte engine/CBankFileDataTypeCount.h (FABLE_RETAIL_CBANKFILE_READENTRIES_PASS26, the opt-in 0x009CFBC0 uses).
//   Explicitly instantiated: this row's pick-any home, comdat_cmp IDENTICAL to 0x009CFBC0's copy (and the helpers both emit).
#define FABLE_RETAIL_CBANKFILE_READENTRIES_PASS26
#include "engine/CBankFileDataTypeCount.h"
#include "stlport/fable_containers.h"
template std::vector<CBankFileDataTypeCount>::vector(unsigned int);
