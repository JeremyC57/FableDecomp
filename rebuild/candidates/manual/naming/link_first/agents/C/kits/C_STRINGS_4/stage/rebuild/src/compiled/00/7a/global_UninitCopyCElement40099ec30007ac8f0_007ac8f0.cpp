// std::__uninitialized_copy(const CCharString* first, const CCharString* last, CCharString* result, const __false_type&) -- copy-construct a range of strings
//   (STLport stl/_uninitialized.h)
// Leaf: ??$__uninitialized_copy@PBVCCharString@@PAV1@@std@@YIPAVCCharString@@PBV1@0PAV1@ABU__false_type@0@@Z
// Retail: Fable.exe @ 0x007AC8F0, 46 bytes, __fastcall, `ret 8`.
// Name: best evidence, not proven (nothing in the image refers to it): the library function by its shape, the element by its copy constructor
//   0x0099EC30 = CCharString. Its twin 0x0044B120 holds the instantiation with a non-const source, so this one has the const source of a vector copy.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "fable_string.h"
#include "stlport/fable_containers.h"

template CCharString* __fastcall std::__uninitialized_copy(const CCharString*, const CCharString*, CCharString*, const std::__false_type&);
