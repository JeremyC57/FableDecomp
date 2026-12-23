// std::vector::reserve(size_type n) -- (vector<CVertexGroupBlockOptimiser::CBlockInfo>) STLport reserve of the 12-byte block-candidate records: when capacity() < n, allocate n slots, copy the records over and free the old block (or just allocate when empty), keep the size
// Leaf: ?reserve@?$vector@VCBlockInfo@CVertexGroupBlockOptimiser@@V?$allocator@VCBlockInfo@CVertexGroupBlockOptimiser@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ADB960, 209 bytes (+15 int3 padding), thiscall, `ret 4`.
// Identity: the manifest's "std::vector::reserve_12byte" is descriptive. The only caller 0x00ADA022 is
//   CVertexGroupBlockOptimiser::AddBlocks 0x00AD9F10 reserving a local vector; the element is Ego_r.pdb
//   CVertexGroupBlockOptimiser::CBlockInfo (BlockIndex, Cost, Benefit: 12 bytes, the record the landed __linear_insert
//   0x00ADBC50 sorts); __uninitialized_copy 0x00ADA7E0 is its placement copy (callers here, 0x00ADA91C and the fill
//   insert 0x00ADBD50).
// Callees: malloc 0x00BFEA0E, __uninitialized_copy(first, last, result, const __false_type&) 0x00ADA7E0 (`__fastcall`,
//   the tag by reference), free 0x00BFEA14.
// Shape: STLport 4.6 vector.c reserve; the element's trivial destructor leaves the null-tested free of `_M_clear`. The copy gets the address of the live `n`
//   argument slot as its tag. Body: the shared stlport/fable_containers.h (reserve opt-ins as the row 0x0077E580).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "stlport/fable_containers.h"
class CVertexGroupBlockOptimiser {
public:
    class CBlockInfo {                                      // Ego_r.pdb, 12 bytes
    public:
        unsigned long BlockIndex;                           // +0x00
        long          Cost;                                 // +0x04
        long          Benefit;                              // +0x08
    };
};
template void std::vector<CVertexGroupBlockOptimiser::CBlockInfo>::reserve(size_t);
