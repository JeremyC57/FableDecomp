// std::vector<CCountedPointer<CEngineSceneGrid> >::_M_fill_insert(position, n, x) -- insert n copies of x at position
// Leaf: ?_M_fill_insert@?$vector@V?$CCountedPointer@VCEngineSceneGrid@@@@V?$allocator@V?$CCountedPointer@VCEngineSceneGrid@@@@@std@@@std@@QAEXPAV?$CCountedPointer@VCEngineSceneGrid@@@@IABV3@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B97E90, 300 bytes, thiscall, `ret 0Ch`. STLport 4.6.
//   The element is that of CEngineSceneMap::GridLevels, a CArray<CCountedPointer<CEngineSceneGrid> > at +0x18 (Ego_r.pdb): CEngineSceneMap::Initialise
//   0x00B949A0 calls the resize of that array, 0x00B982B0, and it reaches this function through the two-argument resize 0x00B98170.
// Callers: resize(n, x) 0x00B98170 and a jump at 0x00B98090.
// Callees: __uninitialized_copy 0x00B95F60, uninitialized_fill_n 0x00B96150, __copy_backward 0x00B96280, fill 0x00B96760, _M_insert_overflow 0x00B97CB0,
//   operator delete 0x00BFE9BC (the counter of the local copy of x).
#define FABLE_RETAIL_GROUP_REMAP_PASS29
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_FILL_FASTCALL
#define FABLE_RETAIL_STLP_PASS22_COPY_BACKWARD_FASTCALL
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
class CEngineSceneGrid;

template void std::vector<CCountedPointer<CEngineSceneGrid> >::_M_fill_insert(CCountedPointer<CEngineSceneGrid>*, unsigned int, const CCountedPointer<CEngineSceneGrid>&);
