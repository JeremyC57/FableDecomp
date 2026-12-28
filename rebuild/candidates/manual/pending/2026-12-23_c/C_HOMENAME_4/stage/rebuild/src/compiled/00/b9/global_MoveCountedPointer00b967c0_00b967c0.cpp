// std::__copy(first, last, result, tag, distance) -- assign the counted pointers from first to last to the ones at result, return the end
// Leaf: ??$__copy@PAV?$CCountedPointer@VCEngineSceneGrid@@@@PAV1@H@std@@YIPAV?$CCountedPointer@VCEngineSceneGrid@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B967C0, 115 bytes, fastcall, `ret 0Ch`. STLport 4.6 stl/_algobase.h.
//   The element is that of CEngineSceneMap::GridLevels, a CArray<CCountedPointer<CEngineSceneGrid> > at +0x18 (Ego_r.pdb); the callers name it.
// Caller: resize 0x00B98170, by way of the erase expanded in it.
// Callees: operator delete 0x00BFE9BC (the counter of a pointer that was the last one).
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

template CCountedPointer<CEngineSceneGrid>* __fastcall std::__copy(CCountedPointer<CEngineSceneGrid>*, CCountedPointer<CEngineSceneGrid>*, CCountedPointer<CEngineSceneGrid>*, const std::random_access_iterator_tag&, int*);
