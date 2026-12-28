// std::vector::operator=(const vector<CEngineTextureDecal>& x) -- STLport vector assignment of engine texture decals: reallocate and copy when x exceeds the capacity, else assign over the live elements and destroy the surplus or copy-construct the tail
// Leaf: ??4?$vector@VCEngineTextureDecal@@V?$allocator@VCEngineTextureDecal@@@std@@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0077B860, length 320 bytes (thiscall, `ret 4`, returns this).
// Identity: the catalog label "Vector_Assign_CBodyPartMesh" is propagated (Ego_r.pdb CBodyPartMesh is 28 bytes). The
//   20-byte element (`imul 66666667h ; sar edx,3`) is the retail CEngineTextureDecal {OriginalTextureIndex, DecalID,
//   vector<CCompositeBlendDesc> OverlaidBlends}: the old block goes through vector<CEngineTextureDecal>::_M_clear
//   0x0070B1C0 (the landed _M_insert_overflow 0x0070B240's callee) and the element copy/assignment helpers copy two
//   words plus a vector of 16-byte CCompositeBlendDescs. Caller: NGraphicAppearance::CTCGraphicAppearanceAnimatedMesh
//   0x0077B350 (the STLport COMDATs of that TU).
// Callees: malloc 0x00BFEA0E (allocator::allocate), __uninitialized_copy<const T*, T*> 0x0077B700 (twice), _M_clear
//   0x0070B1C0, __copy(first, last, result, random_access_iterator_tag, int*) 0x0077B7A0 (twice), _Destroy(first, last)
//   0x00709940.
// Shape: byte twin of 0x0076B1E0 (vector<ParticleAndEndPoints>::operator=): STLport 4.x vector.c `operator=` verbatim
//   with _M_allocate_and_copy and __copy_ptrs inline; the const-pointer helpers are visible out-of-line
//   bodies (stlport/fable_containers.h) that never read their tags, so VC7.1 homes every tag on the dead `x` slot (which also keeps x._M_finish).
// Inline-budget: noinline through FABLE_STLP_OUTOFLINE_UNINIT_COPY -- the two __uninitialized_copy calls (0x0077B700), out of line in retail;
//   without it the row differs at 0xc.
// Inline-budget: forceinline through FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COPY_FORCEINLINE_PASS26 -- the colour copy in this unit's copy of 0x005BAF28;
//   without it that copy is wrong.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL            // 0x0070B1C0
#define FABLE_RETAIL_STLP_DESTROY_RANGE_FASTCALL_DECL  // 0x00709940
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY               // 0x0077B700
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COPY_FORCEINLINE_PASS26
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_COPY_OWNER_PASS26
#define FABLE_RETAIL_STLP_BLEND_VECTOR_COPY_OWNERS_PASS26   // the bodies of 0x005BB346 and 0x005BAA6B
#define FABLE_RETAIL_CENGINETEXTUREDECAL_INLINE_GENERATED_COPY_PASS26
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CCompositeBlendDesc.h"
extern template std::vector<CCompositeBlendDesc>& std::vector<CCompositeBlendDesc>::operator=(const std::vector<CCompositeBlendDesc>&);   // 0x006CADE0
#include "engine/CEngineTextureDecal_STLHelpers.h"

template std::vector<CEngineTextureDecal>& std::vector<CEngineTextureDecal>::operator=(const std::vector<CEngineTextureDecal>&);
