// std::vector<CCardPositionsDef>::_M_insert_overflow(CCardPositionsDef*, const CCardPositionsDef&, const __false_type&, size_type, bool) -- STLport 4.6 _vector.c: moves the vector to larger storage with n copies at the position
// Leaf: ?_M_insert_overflow@?$vector@VCCardPositionsDef@@V?$allocator@VCCardPositionsDef@@@std@@@std@@IAEXPAVCCardPositionsDef@@ABV3@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004F9FA3, 228 bytes, thiscall, `ret 14h`, compiled for size with a frame pointer; one call, at 0x004F9F56 in _M_fill_insert 0x004F9DF8.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source.
// Callees: malloc 0x00BFEA0E, _Construct 0x004EBDF1 and _M_clear 0x004EBD8D.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
#pragma optimize("y", off)
#include "engine/CCardPositionsDef.h"

template void std::vector<CCardPositionsDef>::_M_insert_overflow(CCardPositionsDef*, const CCardPositionsDef&, const std::__false_type&, unsigned int, bool);
