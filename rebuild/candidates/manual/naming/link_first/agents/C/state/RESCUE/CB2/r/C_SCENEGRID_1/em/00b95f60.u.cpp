// std::__uninitialized_copy(first, last, result, tag) -- copy the counted pointers from first to last into raw memory, return the end
// Leaf: ??$__uninitialized_copy@PAV?$CCountedPointer@VCEngineSceneGrid@@@@PAV1@@std@@YIPAV?$CCountedPointer@VCEngineSceneGrid@@@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B95F60, 50 bytes, fastcall, `ret 8`. STLport 4.6.
//   The element is that of CEngineSceneMap::GridLevels, a CArray<CCountedPointer<CEngineSceneGrid> > at +0x18 (Ego_r.pdb): CEngineSceneMap::Initialise
//   0x00B949A0 calls the resize of that array, 0x00B982B0, and it reaches this function through the two-argument resize 0x00B98170.
// Callers: _M_fill_insert 0x00B97E90 and _M_insert_overflow 0x00B97CB0, both twice.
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

template CCountedPointer<CEngineSceneGrid>* __fastcall std::__uninitialized_copy(CCountedPointer<CEngineSceneGrid>*, CCountedPointer<CEngineSceneGrid>*, CCountedPointer<CEngineSceneGrid>*, const std::__false_type&);
