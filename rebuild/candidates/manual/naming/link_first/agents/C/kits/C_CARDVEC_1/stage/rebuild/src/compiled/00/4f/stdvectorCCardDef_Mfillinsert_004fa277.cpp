// std::vector<CCardDef>::_M_fill_insert -- STLport 4.6 _vector.c: puts n copies of a card definition at the position
// Leaf: ?_M_fill_insert@?$vector@VCCardDef@@V?$allocator@VCCardDef@@@std@@@std@@QAEXPAVCCardDef@@IABV3@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004FA277, 364 bytes, thiscall, `ret 0Ch`; one call, at 0x004FA1E5 in resize 0x004FA1A8. A unit compiled for size, with a frame pointer.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source.
// Callees: CParentDefClassBase copy constructor 0x0046EE98 and operator= 0x00431ED0, _Construct 0x004EC08A, __copy_backward_ptrs 0x004FA3E3, uninitialized_fill_n 0x004FA516, _M_insert_overflow 0x004FA434.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCARDDEF_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_FORCEINLINE
#define FABLE_RETAIL_STLP_COPY_BACKWARD_PTRS_DECL_ONLY
#define FABLE_RETAIL_STLP_FILL_FORCEINLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
#include "engine/CCardDef.h"
#pragma optimize("y", off)

template void std::vector<CCardDef>::_M_fill_insert(CCardDef*, unsigned int, const CCardDef&);
