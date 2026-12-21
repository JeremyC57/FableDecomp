// std::__copy_backward<CArray<long>*, CArray<long>*, int>(.., const random_access_iterator_tag&, int*) -- STLport 4.6 _algobase.h counted random-access copy_backward over 12-byte CArray<long> elements (assignment through the out-of-line vector<long>::operator=), return result.
// Leaf: ??$__copy_backward@PAV?$CArray@J@@PAV1@H@std@@YIPAV?$CArray@J@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AFE530, 66 bytes, __fastcall (first ecx, last edx), ret 0Ch. RELOCATION_MATCH; __fastcall through the header's existing FABLE_RETAIL_STLP_PASS22_COPY_BACKWARD_FASTCALL opt-in (no per-row flag).
// Identity: spelt as its caller 0x00AFE7C0 binds it (reloc_bindings); 2 / 2 shared COMDATs comdat_cmp IDENTICAL to 0x00AFE7C0. Form of the landed sibling __copy<CArray<long>*> 0x00AF72D0 (engine/CArray.h, FABLE_RETAIL_STLP_VECTOR_ASSIGN).
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_PASS22_COPY_BACKWARD_FASTCALL
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "engine/CArray.h"
template CArray<long> * FABLE_FASTCALL std::__copy_backward<CArray<long> *, CArray<long> *, int>(CArray<long> *, CArray<long> *, CArray<long> *, std::random_access_iterator_tag const &, int *);
