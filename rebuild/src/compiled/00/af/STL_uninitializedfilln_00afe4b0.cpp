// std::__uninitialized_fill_n(CArray<long>* first, unsigned int n, const CArray<long>& x, const __false_type&) -- put n copies of a particle primitive list into raw memory; returns the end of the run
// Leaf: ??$__uninitialized_fill_n@PAV?$CArray@J@@IV1@@std@@YIPAV?$CArray@J@@PAV1@IABV1@ABU__false_type@0@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AFE4B0, 127 bytes, `__fastcall`, `ret 8`.
// Callers: vector<CArray<long> >::_M_insert_overflow 0x00AFE6F0 and its fill insert.
// Calls: malloc, memmove; the copy of the vector is expanded.
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "engine/CArray.h"

template CArray<long>* FABLE_FASTCALL std::__uninitialized_fill_n<CArray<long>*, unsigned int, CArray<long> >(CArray<long>*, unsigned int, const CArray<long>&, const std::__false_type&);
