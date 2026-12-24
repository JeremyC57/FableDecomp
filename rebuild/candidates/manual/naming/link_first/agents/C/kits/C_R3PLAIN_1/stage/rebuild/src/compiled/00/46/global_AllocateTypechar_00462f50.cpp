// protected: bool * __thiscall std::vector<bool, class std::allocator<bool>>::_M_allocate_and_copy<bool const *>(unsigned int, bool const *, bool const *)
// Leaf: ??$_M_allocate_and_copy@PB_N@?$vector@_NV?$allocator@_N@std@@@std@@IAEPA_NIPB_N0@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00462F50, 45 bytes, `ret 0Ch`. Callees: malloc 0x00BFEA0E (inline allocator, no call for n == 0),
// std::__uninitialized_copy<const bool*, bool*>(..., const __true_type&) 0x00462F1F, __fastcall, out of line; the landed row 0x00462E78 calls it by the same name.
#pragma optimize("s",on)
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_ORIGINAL_TRUE_UNINIT_COPY_PASS22
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#include "stlport/fable_containers.h"
namespace std { template <> bool* __uninitialized_copy(const bool*, const bool*, bool*, const __true_type&); }   // 0x00462F1F, declared only
template bool* std::vector<bool>::_M_allocate_and_copy(unsigned int, const bool*, const bool*);
