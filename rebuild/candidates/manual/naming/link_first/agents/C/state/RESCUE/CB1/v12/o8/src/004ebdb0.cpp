// std::__copy_ptrs(const CCardPositionsDef*, const CCardPositionsDef*, CCardPositionsDef*, const __false_type&) -- STLport 4.6 _algobase.h: assigns the range forwards, element by element
// Leaf: ??$__copy_ptrs@PBVCCardPositionsDef@@PAV1@@std@@YIPAVCCardPositionsDef@@PBV1@0PAV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EBDB0, 65 bytes, the range in ecx and edx, `ret 8`, compiled for size; two calls, at 0x004EBD25 and 0x004EBD55 in operator= 0x004EBCA9.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source.
// Callees: CParentDefClassBase::operator= 0x00431ED0 and vector<C2DVector>::operator= 0x0046EABD, the two parts of the element's own assignment.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCARDPOSITIONSDEF_COPY_FORCEINLINE
#define FABLE_RETAIL_CCARDPOSITIONSDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#define FABLE_RETAIL_STLP_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
#include "engine/CCardPositionsDef.h"

template CCardPositionsDef* FABLE_FASTCALL std::__copy_ptrs<const CCardPositionsDef*, CCardPositionsDef*>(const CCardPositionsDef*, const CCardPositionsDef*, CCardPositionsDef*, const std::__false_type&);
