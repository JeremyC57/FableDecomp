// std::vector<CObjectFamilyEntry>::_M_insert_overflow(..) -- the growth path: a new block, the old entries and the new ones copied into it
// Leaf: ?_M_insert_overflow@?$vector@VCObjectFamilyEntry@@V?$allocator@VCObjectFamilyEntry@@@std@@@std@@IAEXPAVCObjectFamilyEntry@@ABV3@ABU__false_type@2@I_N@Z
// Inline-budget: __uninitialized_copy and __uninitialized_fill_n are __forceinline (switches of the shared header) -- Fable.exe has both expanded at every site; with plain inline the size unit calls them: 198 bytes without the first switch, 221 without the second, 232 in Fable.exe.
// Name: no PDB lists this instance; the STLport 4.6 name on the proven types. Retail: Fable.exe (TLC, VC7.1) @ 0x0046C5F8, 232 bytes.
// The only caller is _M_fill_insert 0x0046C4A4 of the same vector.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_REWARD_PICKUP_PASS27
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CObjectFamilyDef.h"
#pragma optimize("y", off)
#pragma optimize("s", on)

template void std::vector<CObjectFamilyEntry>::_M_insert_overflow(CObjectFamilyEntry*, const CObjectFamilyEntry&, const std::__false_type&, unsigned int, bool);
