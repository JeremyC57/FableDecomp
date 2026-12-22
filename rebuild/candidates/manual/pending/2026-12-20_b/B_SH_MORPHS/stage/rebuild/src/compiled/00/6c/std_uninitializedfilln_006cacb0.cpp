// std::__uninitialized_fill_n(CCompositeBlendDesc* first, unsigned int n, const CCompositeBlendDesc& x, const __false_type&) -- STLport: copy-construct n raw blend descriptors from x, return the end
// Leaf: ??$__uninitialized_fill_n@PAVCCompositeBlendDesc@@IV1@@std@@YIPAVCCompositeBlendDesc@@PAV1@IABV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006CACB0, length 128 bytes, `__fastcall` (first in ecx, n in edx, x and
//   the empty tag reference on the stack), `ret 8`.
// Identity: single caller vector<CCompositeBlendDesc>::_M_insert_overflow 0x006CAF10 (0x006CAF8A, the `fill_len != 1`
//   arm: `ecx = position, edx = fill_len, push x, push &tag`; the `fill_len == 1` arm calls the out-of-line copy
//   constructor ??0CCompositeBlendDesc@@QAE@ABV0@@Z 0x005BA48A directly, and the next callee is __uninitialized_copy
//   0x006CAC20, landed). Element and copy as in the landed 0x006CAC20: 16 bytes, the colours copied through
//   CRGBColour's copy constructor -> inline Set(r, g, b, a) (all four channel bytes loaded before they are stored).
// Shape: STLport 4.x verbatim, `for (; __n > 0; --__n, ++__cur) _Construct(&*__cur, __x); return __cur;` from a /Gr TU;
//   the placement new null-tests the slot, two channel bytes spill to the `push ecx` word and the dead `x` slot.
// B_SH_MORPHS (2026-12-22): the row-local models the notes above mention are replaced by the shared headers; 0x005BA48A is the shared CCompositeBlendDesc copy constructor, equal to its home.
// DRAFT (SR17, not compiled), the form of SR2 recipes/homes/006cac20.cpp for the fill twin. Keep the header comment block of the landed row.
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COPY_FORCEINLINE_PASS26
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_COPY_OWNER_PASS26
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "engine/CCompositeBlendDesc.h"
#include "stlport/fable_containers.h"
template CCompositeBlendDesc* __fastcall std::__uninitialized_fill_n(CCompositeBlendDesc*, unsigned int, const CCompositeBlendDesc&, const std::__false_type&);
