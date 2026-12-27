// std::__copy_backward_ptrs(CCardPositionsDef*, CCardPositionsDef*, CCardPositionsDef*, const __false_type&) -- STLport 4.6 _algobase.h: assigns the range backwards, element by element
// Leaf: ??$__copy_backward_ptrs@PAVCCardPositionsDef@@PAV1@@std@@YIPAVCCardPositionsDef@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004F9F62, 65 bytes, the range in ecx and edx, `ret 8`, compiled for size; one call, at 0x004F9E9F in _M_fill_insert 0x004F9DF8.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source.
// Callees: CParentDefClassBase::operator= 0x00431ED0 and vector<C2DVector>::operator= 0x0046EABD, the two parts of the element's own assignment.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCARDPOSITIONSDEF_COPY_FORCEINLINE
#define FABLE_RETAIL_CCARDPOSITIONSDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_THEME_FILL_HELPERS_PASS30   // __copy_backward_ptrs is __fastcall
#define FABLE_RETAIL_STLP_COPY_BACKWARD_FORCEINLINE
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
#include "engine/CCardPositionsDef.h"

template CCardPositionsDef* FABLE_FASTCALL std::__copy_backward_ptrs<CCardPositionsDef*, CCardPositionsDef*>(CCardPositionsDef*, CCardPositionsDef*, CCardPositionsDef*, const std::__false_type&);
