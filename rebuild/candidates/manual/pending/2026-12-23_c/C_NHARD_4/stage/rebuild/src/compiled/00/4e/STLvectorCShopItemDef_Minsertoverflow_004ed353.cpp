// std::vector<CShopItemDef>::_M_insert_overflow(CShopItemDef* position, const CShopItemDef& x, const __false_type&, size_t fill_len, bool atend) -- STLport regrowth of the 72-byte shop item def vector: allocate size + max(size, n), copy the head, construct the n new elements, copy the tail unless appending, release the old block
// Leaf: ?_M_insert_overflow@?$vector@VCShopItemDef@@V?$allocator@VCShopItemDef@@@std@@@std@@IAEXPAVCShopItemDef@@ABV3@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004ED353, 228 bytes, `ret 14h` (thiscall).
// Caller: 0x004ED2E6 (the vector's push_back / insert overflow path).
// Form: as row 0x004FA434 (the same template function), the types as in row 0x004DA5BD, shared headers.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CShopItemDef.h"
#pragma optimize("s", on)
#pragma optimize("y", off)
template void std::vector<CShopItemDef, std::allocator<CShopItemDef> >::_M_insert_overflow(CShopItemDef *, CShopItemDef const &, std::__false_type const &, unsigned int, bool);
