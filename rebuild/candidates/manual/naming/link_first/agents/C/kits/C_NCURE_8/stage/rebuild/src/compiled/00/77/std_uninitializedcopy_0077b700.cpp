// std::__uninitialized_copy(first, last, result, tag) -- Copy-construct records into uninitialized storage.
// Leaf: ??$__uninitialized_copy@PBVCEngineTextureDecal@@PAV1@@std@@YIPAVCEngineTextureDecal@@PBV1@0PAV1@ABU__false_type@0@@Z
// Flags: /Gr
// Inline-budget: FABLE_FORCEINLINE on the decal copy (_CENGINETEXTUREDECAL_INLINE_GENERATED_COPY_PASS26) -- the loop expands it; without it the loop calls it (46 bytes).
#define FABLE_RETAIL_STLP_BLEND_VECTOR_COPY_OWNERS_PASS26   // vector<CCompositeBlendDesc> copy 0x005BB346 and its callees are size code
#define FABLE_RETAIL_CENGINETEXTUREDECAL_INLINE_GENERATED_COPY_PASS26
#include <new>
#include "engine/CEngineTextureDecal_STLHelpers.h"
namespace std {
template CEngineTextureDecal* __fastcall __uninitialized_copy<const CEngineTextureDecal*,CEngineTextureDecal*>(const CEngineTextureDecal*,const CEngineTextureDecal*,CEngineTextureDecal*,const __false_type&);
}