// std::__uninitialized_fill_n<C3DGeneratorObject*, unsigned int, C3DGeneratorObject>(.., const __false_type&) -- STLport 4.6 _uninitialized.h: placement copy-construct n 64-byte mesh generator objects at first, return the end.
// Leaf: ??$__uninitialized_fill_n@PAVC3DGeneratorObject@@IV1@@std@@YIPAVC3DGeneratorObject@@PAV1@IABV1@ABU__false_type@0@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A31F20, __fastcall (first ecx, n edx), ret 8. RELOCATION_MATCH under the row's existing catalog flag /Gr (unchanged).
// Identity: spelt as its callers vector<C3DGeneratorObject>::_M_insert_overflow 0x00A33C50 and ::_M_fill_insert 0x00A33F80 bind it (reloc_bindings); 3 / 3 shared COMDATs comdat_cmp IDENTICAL to each. Element engine/C3DGeneratorObject.h.
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C3DGeneratorObject.h"
template C3DGeneratorObject * FABLE_FASTCALL std::__uninitialized_fill_n<C3DGeneratorObject *, unsigned int, C3DGeneratorObject>(C3DGeneratorObject *, unsigned int, C3DGeneratorObject const &, std::__false_type const &);
