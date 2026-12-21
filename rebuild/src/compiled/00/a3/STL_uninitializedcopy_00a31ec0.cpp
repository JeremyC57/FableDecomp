// std::__uninitialized_copy<C3DGeneratorObject*, C3DGeneratorObject*>(.., const __false_type&) -- STLport 4.6 _uninitialized.h: placement copy-construct [first, last) of 64-byte mesh generator objects into raw storage at result, return the end.
// Leaf: ??$__uninitialized_copy@PAVC3DGeneratorObject@@PAV1@@std@@YIPAVC3DGeneratorObject@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A31EC0, __fastcall (first ecx, last edx), ret 8. RELOCATION_MATCH; __fastcall through the header's existing FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26 opt-in (no per-row flag).
// Identity: spelt as its callers vector<C3DGeneratorObject>::_M_insert_overflow 0x00A33C50 and ::_M_fill_insert 0x00A33F80 bind it (reloc_bindings); 4 / 4 shared COMDATs comdat_cmp IDENTICAL to each. Element engine/C3DGeneratorObject.h (Ego_r.pdb, 0x40 bytes).
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C3DGeneratorObject.h"
template C3DGeneratorObject * FABLE_FASTCALL std::__uninitialized_copy<C3DGeneratorObject *, C3DGeneratorObject *>(C3DGeneratorObject *, C3DGeneratorObject *, C3DGeneratorObject *, std::__false_type const &);
