// std::vector<CEngineGraphic>::_M_allocate_and_copy(size_type n, const CEngineGraphic* first, const CEngineGraphic* last) -- STLport 4.6 _vector.h: allocate n elements (none for zero) and copy-construct [first, last) into them; returns the block
// Leaf: ??$_M_allocate_and_copy@PBVCEngineGraphic@@@?$vector@VCEngineGraphic@@V?$allocator@VCEngineGraphic@@@std@@@std@@IAEPAVCEngineGraphic@@IPBV2@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E6088, 66 bytes, `ret 0Ch` (size-optimised TU: unaligned entry,
//   `pop ecx` after malloc). `this` (the vector) is never read: the allocator is empty.
// Identity (proven): its one caller is the operator= of the same vector, 0x004E5F70, which binds this name.
// Callees: malloc 0x00BFEA0E (not called for n == 0).
// Form: explicit instantiation of the protected member template of stlport/fable_containers.h on the element of engine/CEngineGraphic.h; it had a vector of its own.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CEngineGraphic.h"
template CEngineGraphic* std::vector<CEngineGraphic>::_M_allocate_and_copy<const CEngineGraphic*>(unsigned int, const CEngineGraphic*, const CEngineGraphic*);
