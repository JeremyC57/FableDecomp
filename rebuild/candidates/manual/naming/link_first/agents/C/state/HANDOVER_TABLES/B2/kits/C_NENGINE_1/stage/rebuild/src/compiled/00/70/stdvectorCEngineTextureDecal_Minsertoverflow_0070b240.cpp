// protected: void __thiscall std::vector<CEngineTextureDecal, std::allocator<CEngineTextureDecal>>::_M_insert_overflow(CEngineTextureDecal *, CEngineTextureDecal const &, std::__false_type const &, unsigned int, bool)
// Leaf: ?_M_insert_overflow@?$vector@VCEngineTextureDecal@@V?$allocator@VCEngineTextureDecal@@@std@@@std@@IAEXPAVCEngineTextureDecal@@ABV3@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0070B240, length 218 bytes (+ int3 padding). __fastcall (this in ecx), `ret 14h`.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
// Callees: malloc 0x00BFEA0E, __uninitialized_copy 0x0070AA50, vector<CCompositeBlendDesc>'s copy constructor 0x005BB346 (one new element),
//   __uninitialized_fill_n 0x0070AAF0, _M_clear 0x0070B1C0.
// Inline-budget: /d2inlT48 -- vector<CCompositeBlendDesc>'s copy constructor: the two helpers expand it, this function calls it, as in Fable.exe
//   (T46 and T50 the same; without the flag _Construct is called here).
// Flags: /O2 /Oy /W3 /d2inlT48
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_BLEND_VECTOR_COPY_OWNERS_PASS26   // vector<CCompositeBlendDesc> copy 0x005BB346, 0x005BAA6B, 0x005BAF28 are size code
#define FABLE_RETAIL_CENGINETEXTUREDECAL_INLINE_GENERATED_COPY_PASS26   // the decal's copy is expanded
#include "engine/CEngineTextureDecal_STLHelpers.h"
template void std::vector<CEngineTextureDecal>::_M_insert_overflow(CEngineTextureDecal*, const CEngineTextureDecal&, const std::__false_type&, unsigned int, bool);
