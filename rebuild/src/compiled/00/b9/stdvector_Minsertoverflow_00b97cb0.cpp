// std::vector<CCountedPointer<CEngineSceneGrid> >::_M_insert_overflow(position, x, tag, fill_len, atend) -- move the array to a larger block and put fill_len copies of x at position
// Leaf: ?_M_insert_overflow@?$vector@V?$CCountedPointer@VCEngineSceneGrid@@@@V?$allocator@V?$CCountedPointer@VCEngineSceneGrid@@@@@std@@@std@@IAEXPAV?$CCountedPointer@VCEngineSceneGrid@@@@ABV3@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B97CB0, 218 bytes, thiscall, `ret 14h`. STLport 4.6.
//   The element is that of CEngineSceneMap::GridLevels, a CArray<CCountedPointer<CEngineSceneGrid> > at +0x18 (Ego_r.pdb): CEngineSceneMap::Initialise
//   0x00B949A0 calls the resize of that array, 0x00B982B0, and it reaches this function through the two-argument resize 0x00B98170.
// Callers: _M_fill_insert 0x00B97E90 and push_back 0x00B98000.
// Callees: malloc 0x00BFEA0E, __uninitialized_copy 0x00B95F60, __uninitialized_fill_n 0x00B95FA0, __destroy_aux 0x00B96920, free 0x00BFEA14.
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

template void std::vector<CCountedPointer<CEngineSceneGrid> >::_M_insert_overflow(CCountedPointer<CEngineSceneGrid>*, const CCountedPointer<CEngineSceneGrid>&, const std::__false_type&, unsigned int, bool);
