// std::vector<CVertexGroupBlock>::reserve(unsigned int n) -- grow the optimiser's block vector's storage to n blocks: copy the blocks into new storage, destroy and free the old run
// Flags: /Gr
// Leaf: ?reserve@?$vector@VCVertexGroupBlock@@V?$allocator@VCVertexGroupBlock@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ADCB90, 0xE2 bytes (+ int3 padding), thiscall, `ret 4`.
// Identity: 0x18-byte elements (`/ 24` by `imul 2AAAAAABh ; sar edx,2`) copied by __uninitialized_copy<CVertexGroupBlock*,
// CVertexGroupBlock*> 0x00ADC330 and destroyed by __destroy_aux<CVertexGroupBlock*> 0x00ADC190: Ego_r.pdb
// vector<CVertexGroupBlock>::reserve.
// Callees: malloc @ 0x00BFEA0E (allocate(n)), __uninitialized_copy @ 0x00ADC330, __destroy_aux @ 0x00ADC190, free @
// 0x00BFEA14 (the old storage).
// Port: shared stlport/fable_containers.h (reserve as in landed 0x0077E580) and engine/CVertexGroupBlock.h as in landed 0x00ADC190.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_TREE_ULONG_LONG_SIZE_OWNER
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CVERTEXGROUPBLOCK_MEMBERS
#define FABLE_RETAIL_CVERTEXGROUPBLOCK_DTOR_INLINE
#define FABLE_RETAIL_STLP_MAP_COPY_OUTOFLINE                 // the map copy constructor 0x00A96E40, called by the element copies
#include "engine/CArray.h"
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
#include "engine/CVertexGroupBlock.h"

template void std::vector<CVertexGroupBlock>::reserve(unsigned int);
