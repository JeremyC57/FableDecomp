// std::vector<std::pair<CCharString, CSymbolMap::CSymbolInfo> >::reserve(size_t n) (STLport _vector.h): when the capacity is below n, copy the entries into
// a new block of n elements and free the old one.
// Leaf: ?reserve@?$vector@U?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@V?$allocator@U?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@@2@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E72C0, length 186 bytes (`ret 4`). Caller: the temporary of CArray::DeallocateUnusedMemory 0x009E7C70.
// Callees: malloc 0x00BFEA0E, free 0x00BFEA14, __uninitialized_copy 0x009E6270, __destroy_aux 0x006FBCC0.
// Shape: the shared STLport vector; __uninitialized_copy and __destroy_aux are functions of their own here (FABLE_STLP_OUTOFLINE_UNINIT_COPY,
//   FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL), _M_allocate_and_copy, _M_clear and _M_set are inline.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#include "stlport/fable_containers.h"
#include "engine/CSymbolMap.h"
#include "engine/CArray.h"
template void std::vector<std::pair<CCharString, CSymbolMap::CSymbolInfo> >::reserve(size_t);
