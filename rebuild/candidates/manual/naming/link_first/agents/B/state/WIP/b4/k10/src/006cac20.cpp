// std::__uninitialized_copy for CCompositeBlendDesc -- STLport 4.6: copy-construct [first, last) into raw storage at result and return the end
// Leaf: ??$__uninitialized_copy@PAVCCompositeBlendDesc@@PAV1@@std@@YIPAVCCompositeBlendDesc@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006CAC20, length 139 bytes, `ret 8`.
// Identity (FINDINGS chunk 387; the landed leaf named a const first argument in a private namespace): the callers pass
//   mutable pointers -- vector<CCompositeBlendDesc>::_M_insert_overflow 0x006CAF10 (0x006CAF59 `(_M_start, position)`,
//   0x006CAFA6 `(position, _M_finish)`) and vector<CCompositeBlendDesc>::push_back 0x006CB010 (0x006CB083, its
//   _M_insert_overflow inline) -- while the const instantiation <const CCompositeBlendDesc*, CCompositeBlendDesc*> is the
//   separate body 0x005BAF28 (vector copy ctor 0x005BB346, operator= 0x006CADE0, _M_allocate_and_copy 0x006CAD30: the
//   STLport `(const_pointer)__x._M_start` arms). No identical-code folding in retail, so the two bodies are two
//   template instantiations. CCompositeBlendDesc is a class (Ego_r.pdb ??0CCompositeBlendDesc@@QAE@ABV0@@Z).
// Element: CCompositeBlendDesc (Ego_r.pdb, 16 bytes: TextureIndex +0, BlendType +4, DiffuseColour +8, SpecularColour
//   +0xC). The implicit copy runs CRGBColour's copy constructor, which goes through the inline Set(r, g, b, a): all four
//   channel bytes are loaded (arguments right to left, one spilled to the `push ecx` frame word) before they are stored.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COPY_FORCEINLINE_PASS26
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_COPY_OWNER_PASS26
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "engine/CCompositeBlendDesc.h"
#include "stlport/fable_containers.h"
template CCompositeBlendDesc* __fastcall std::__uninitialized_copy(CCompositeBlendDesc*, CCompositeBlendDesc*, CCompositeBlendDesc*, const std::__false_type&);
