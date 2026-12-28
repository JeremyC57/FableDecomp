// std::vector<CCardPositionsDef>::_M_fill_insert -- STLport 4.6 _vector.c: puts n copies of a card position definition at the position
// Leaf: ?_M_fill_insert@?$vector@VCCardPositionsDef@@V?$allocator@VCCardPositionsDef@@@std@@@std@@QAEXPAVCCardPositionsDef@@IABV3@@Z
// Flags: /O2 /Oy /W3 /d2inlS16
// Retail: Fable.exe (TLC, VC7.1) @ 0x004F9DF8, 362 bytes, thiscall, `ret 0Ch`; one call, at 0x004F9D70 in resize 0x004F9D32. A unit compiled for size, with a frame pointer.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source.
// Callees: CParentDefClassBase copy constructor 0x0046EE98 and operator= 0x00431ED0, vector<C2DVector> copy constructor 0x004EBE1A and operator= 0x0046EABD,
// _Construct 0x004EBDF1, __copy_backward_ptrs 0x004F9F62, uninitialized_fill_n 0x004FA087, ~CCardPositionsDef 0x004F9CFC, _M_insert_overflow 0x004F9FA3.
// Inline-budget: four devices, one per place; both forms of ~CCardPositionsDef come from one object of size-compiled code. The function calls it, the deleting destructor
//  0x004EBE96 expands it and calls ~vector<C2DVector> 0x00440D60, and ~CCardPositionsDef 0x004F9CFC itself has ~vector expanded. Each device was taken out alone:
//  1. `#pragma optimize("s", on)` for the whole unit: without it the function has 505 bytes for 362, and the deleting destructor 40 for 38.
//  2. /d2inlS16 (smallest) -- the deleting destructor expands ~CCardPositionsDef; at S15 and without the flag it calls it (28 bytes). S17, S20 and S40 give the same as S16.
//  3. FABLE_RETAIL_STLP_THING_FILL_EXIT_PASS33 (shared with 0x00D34B30) -- the call of ~CCardPositionsDef for x_copy at 0x004F9F3B; without it the function has 370 bytes.
//  4. #pragma inline_depth(1) round the class header -- the call of ~vector in the deleting destructor; without it the free stands there in place (44 bytes).
//  Plain C++ and the flag alone do not do it: no /d2inlS<N> gives the function and the copy together.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCARDPOSITIONSDEF_COPY_FORCEINLINE
#define FABLE_RETAIL_CCARDPOSITIONSDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_STLP_THING_FILL_EXIT_PASS33
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_FORCEINLINE
#define FABLE_RETAIL_STLP_COPY_BACKWARD_PTRS_DECL_ONLY
#define FABLE_RETAIL_STLP_FILL_FORCEINLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CParentDefClassBase.h"
#include "engine/C2DVector.h"
#pragma inline_depth(1)
#include "engine/CCardPositionsDef.h"
#pragma inline_depth()

template void std::vector<CCardPositionsDef>::_M_fill_insert(CCardPositionsDef*, unsigned int, const CCardPositionsDef&);
