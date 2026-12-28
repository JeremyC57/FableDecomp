// std::uninitialized_fill_n(first, n, x) -- construct n copies of x in raw memory, return the end
// Leaf: ??$uninitialized_fill_n@PAV?$CCountedPointer@VCEngineSceneGrid@@@@IV1@@std@@YIPAV?$CCountedPointer@VCEngineSceneGrid@@@@PAV1@IABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B96150, 46 bytes, fastcall, `ret 4`. STLport 4.6.
//   The element is that of CEngineSceneMap::GridLevels, a CArray<CCountedPointer<CEngineSceneGrid> > at +0x18 (Ego_r.pdb): CEngineSceneMap::Initialise
//   0x00B949A0 calls the resize of that array, 0x00B982B0, and it reaches this function through the two-argument resize 0x00B98170.
// Caller: _M_fill_insert 0x00B97E90.
// Callees: none.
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

template CCountedPointer<CEngineSceneGrid>* __fastcall std::uninitialized_fill_n(CCountedPointer<CEngineSceneGrid>*, unsigned int, const CCountedPointer<CEngineSceneGrid>&);
