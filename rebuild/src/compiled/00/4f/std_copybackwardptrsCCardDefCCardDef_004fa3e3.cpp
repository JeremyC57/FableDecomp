// std::__copy_backward_ptrs(CCardDef*, CCardDef*, CCardDef*, const __false_type&) -- STLport 4.6 _algobase.h: assigns the range backwards, element by element
// Leaf: ??$__copy_backward_ptrs@PAVCCardDef@@PAV1@@std@@YIPAVCCardDef@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004FA3E3, 81 bytes, the range in ecx and edx, `ret 8`, compiled for size; one call, at 0x004FA318 in _M_fill_insert 0x004FA277.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source.
// Callee: CParentDefClassBase::operator= 0x00431ED0; the two words CardName and CardVal follow it.
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CVECTORMAP_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_PDCB_IMPLICIT_ASSIGN
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_CCARDDEF_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_THEME_FILL_HELPERS_PASS30   // __copy_backward_ptrs is __fastcall
#define FABLE_RETAIL_STLP_COPY_BACKWARD_FORCEINLINE
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/CCardDef.h"
#pragma optimize("s", on)

template CCardDef* FABLE_FASTCALL std::__copy_backward_ptrs<CCardDef*, CCardDef*>(CCardDef*, CCardDef*, CCardDef*, const std::__false_type&);
