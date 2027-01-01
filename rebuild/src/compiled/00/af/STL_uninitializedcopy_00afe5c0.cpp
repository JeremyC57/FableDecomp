// std::__uninitialized_copy(CArray<long>* first, CArray<long>* last, CArray<long>* result, const __false_type&) -- copy a run of particle primitive lists into raw memory; returns the end of the copied run
// Leaf: ??$__uninitialized_copy@PAV?$CArray@J@@PAV1@@std@@YIPAV?$CArray@J@@PAV1@00ABU__false_type@0@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AFE5C0, 115 bytes, `__fastcall`, `ret 8`.
// Callers: vector<CArray<long> >::_M_insert_overflow 0x00AFE6F0 (twice) and its fill insert.
// Calls: malloc, memmove; the copy of the vector is expanded.
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "engine/CArray.h"

template CArray<long>* FABLE_FASTCALL std::__uninitialized_copy<CArray<long>*, CArray<long>*>(CArray<long>*, CArray<long>*, CArray<long>*, const std::__false_type&);
