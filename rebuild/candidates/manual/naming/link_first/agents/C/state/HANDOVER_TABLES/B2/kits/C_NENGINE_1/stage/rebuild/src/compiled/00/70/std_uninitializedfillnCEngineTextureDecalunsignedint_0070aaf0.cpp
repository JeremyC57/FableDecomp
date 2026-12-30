// std::__uninitialized_fill_n(CEngineTextureDecal* first, unsigned int n, const CEngineTextureDecal& x, const __false_type&) -- STLport 4.6: copy-construct n decals (each with its blend list) into raw storage, return the end of the range
// Leaf: ??$__uninitialized_fill_n@PAVCEngineTextureDecal@@IV1@@std@@YIPAVCEngineTextureDecal@@PAV1@IABV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0070AAF0, 135 bytes, __fastcall `ret 8` (first in ecx, n in edx, x and the tag reference on the stack).
// Caller: vector<CEngineTextureDecal>::_M_insert_overflow 0x0070B240.
// Callees: malloc 0x00BFEA0E, __uninitialized_copy<const CCompositeBlendDesc*, CCompositeBlendDesc*> 0x005BAF28 (the blend list's copy constructor is expanded).
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_BLEND_VECTOR_COPY_OWNERS_PASS26   // vector<CCompositeBlendDesc> copy 0x005BB346, 0x005BAA6B, 0x005BAF28 are size code
#define FABLE_RETAIL_CENGINETEXTUREDECAL_INLINE_GENERATED_COPY_PASS26   // the decal's copy is expanded
#include "engine/CEngineTextureDecal_STLHelpers.h"
template CEngineTextureDecal* __fastcall std::__uninitialized_fill_n(CEngineTextureDecal*, unsigned int, const CEngineTextureDecal&, const std::__false_type&);
