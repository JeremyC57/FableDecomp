// std::vector<CPrizeScoreDef>::_M_insert_overflow(position, x, tag, n, atEnd) -- STLport 4.6 _vector.c: grow the block to size + max(size, n) and put the head, n copies of x and (unless atEnd) the tail into it
// Leaf: ?_M_insert_overflow@?$vector@VCPrizeScoreDef@@V?$allocator@VCPrizeScoreDef@@@std@@@std@@IAEXPAVCPrizeScoreDef@@ABV3@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EDD13, 230 bytes, thiscall `ret 14h`; size TU with a frame pointer.
// Identity (proven): its one caller is 0x004EDC8F in _M_fill_insert 0x004EDB3E of the same vector; stride 0x30 = CPrizeScoreDef (Ego_r.pdb).
// Callees: malloc 0x00BFEA0E, std::_Construct<CPrizeScoreDef, CPrizeScoreDef> 0x004EAC30 and _M_clear 0x004EABC2, both out of line.
// Form: explicit instantiation of the member of stlport/fable_containers.h on the element of engine/CPrizeScoreDef.h; it had a vector of its own.
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CPrizeScoreDef.h"
template void std::vector<CPrizeScoreDef, std::allocator<CPrizeScoreDef> >::_M_insert_overflow(CPrizeScoreDef *, CPrizeScoreDef const &, std::__false_type const &, unsigned int, bool);
