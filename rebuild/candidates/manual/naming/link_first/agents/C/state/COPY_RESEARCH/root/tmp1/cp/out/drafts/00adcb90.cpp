// std::vector<CVertexGroupBlock>::reserve(unsigned int n) -- grow the optimiser's block vector's storage to n blocks: copy the blocks into new storage, destroy and free the old run
// Flags: /Gr
// Leaf: ?reserve@?$vector@VCVertexGroupBlock@@V?$allocator@VCVertexGroupBlock@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ADCB90, 0xE2 bytes (+ int3 padding), thiscall, `ret 4`.
// Identity: 0x18-byte elements (`/ 24` by `imul 2AAAAAABh ; sar edx,2`) copied by __uninitialized_copy<CVertexGroupBlock*,
// CVertexGroupBlock*> 0x00ADC330 and destroyed by __destroy_aux<CVertexGroupBlock*> 0x00ADC190: Ego_r.pdb
// vector<CVertexGroupBlock>::reserve. Catalog "Vector_Reallocate_Sized" is descriptive.
// Callees: malloc @ 0x00BFEA0E (allocate(n)), __uninitialized_copy @ 0x00ADC330, __destroy_aux @ 0x00ADC190, free @
// 0x00BFEA14 (the old storage).
// Shape: STLport 4.5 `if (capacity() < n) { old_size = size(); if (_M_start) { tmp = _M_allocate_and_copy(n, _M_start,
// _M_finish); _M_clear(); } else tmp = allocate(n); _M_set(tmp, tmp + old_size, tmp + n); }` -- both empty tags
// (__false_type) are homed on the LIVE `n` argument slot (`lea edx,[esp+18h]`), which needs the two callees' real
// bodies out of line in the TU (the shared containers).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_TREE_ULONG_LONG_SIZE_OWNER
#define FABLE_RETAIL_STLP_MAP_COPY_OUTOFLINE   // 0x00A96E40
#define FABLE_RETAIL_CVERTEXGROUPBLOCK_MEMBERS
#define FABLE_RETAIL_CVERTEXGROUPBLOCK_DTOR_INLINE
#include "engine/CVertexGroupBlock.h"
template void std::vector<CVertexGroupBlock>::reserve(unsigned int);
