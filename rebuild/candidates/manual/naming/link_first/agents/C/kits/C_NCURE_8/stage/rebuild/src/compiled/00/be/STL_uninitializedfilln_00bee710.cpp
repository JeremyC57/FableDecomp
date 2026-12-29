// std::__uninitialized_fill_n(CDecalEntry* first, unsigned int n, const CDecalEntry& x, const __false_type&) -- STLport non-POD fill of n copies of a ((long, long), CEngineTextureDecal) decal-map entry into raw storage: each copy is the key pair, the decal's two words and a deep copy of its blend vector; returns the end
// Leaf: ??$__uninitialized_fill_n@PAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@IU12@@std@@YIPAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@0@PAU10@IABU10@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BEE710, length 155 bytes (`__fastcall`: ecx = first, edx = n;
//   `ret 8`: the value reference and the empty tag reference).
// Identity: renamed (sweep1, 2026-10-25) from CRandomAppearanceMorph::UninitializedFillN (CMorphRecord; the manifest
//   CRandomAppearanceMorph::CopyBodyPartMeshes is propagated). Its caller is the landed
//   std::vector<pair<pair<long,long>,CEngineTextureDecal> >::_M_insert_overflow 0x00BEF830 (call 0x00BEF8D6), which
//   carries this body as its same-TU __uninitialized_fill_n; the element is that vector's 0x1C-byte CDecalEntry
//   (FINDINGS chunk 432; agent432 NOTES): the key pair<long, long>, then Ego_r.pdb CEngineTextureDecal
//   {OriginalTextureIndex, DecalID, vector<CCompositeBlendDesc> OverlaidBlends} (20 bytes in retail: the STLport vector
//   is 12).
// Callees: malloc @ 0x00BFEA0E (the allocator), the blend descriptors' __uninitialized_copy @ 0x005BAF28 (landed;
//   `__fastcall` first/last in ecx/edx, then result and the tag reference).
// Shape: STLport 4.6 `for (; n > 0; --n, ++cur) _Construct(&*cur, x)` (null-checked placement new) over STLport's explicit
//   memberwise pair copy and the decal's implicit copy: two key words, two decal words, then the vector copy constructor
//   (_Vector_base(n, alloc) with the alloc proxy, then the inner __uninitialized_copy with a fresh __false_type tag, which
//   VC places in the dead value-argument slot `[esp+18h]`). `__fastcall` on the template definition.
// Inline-budget: FABLE_FORCEINLINE on _Construct, the pair copy and the decal copy (the three switches _DECAL_CONSTRUCT_INLINE, _DECAL_PAIR_INLINE, _INLINE_GENERATED_COPY) -- the loop expands all three; without any one of them it calls that copy.
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_BLEND_VECTOR_COPY_OWNERS_PASS26   // vector<CCompositeBlendDesc> copy 0x005BB346, 0x005BAA6B, 0x005BAF28 are size code
#define FABLE_RETAIL_CENGINETEXTUREDECAL_INLINE_GENERATED_COPY_PASS26
#define FABLE_RETAIL_STLP_DECAL_PAIR_INLINE_PASS26
#define FABLE_RETAIL_STLP_DECAL_CONSTRUCT_INLINE_PASS26
#include <new>
#include <stddef.h>
#include "engine/CEngineTextureDecal_STLHelpers.h"
#include "engine/CVectorMap.h"

typedef std::pair<long, long> CDecalKey;
typedef std::pair<CDecalKey, CEngineTextureDecal> CDecalEntry;   // 0x1c bytes

template CDecalEntry* __fastcall std::__uninitialized_fill_n(CDecalEntry*, unsigned int, const CDecalEntry&,
                                                              const std::__false_type&);
