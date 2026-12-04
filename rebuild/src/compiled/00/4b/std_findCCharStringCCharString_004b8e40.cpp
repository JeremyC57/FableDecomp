#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
// Leaf: ??$__find@PAVCCharString@@V1@@std@@YIPAVCCharString@@PAV1@0ABV1@ABUrandom_access_iterator_tag@0@@Z
// No component classes are required for this independent STLport instantiation.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"

namespace std {
template CCharString* FABLE_FASTCALL __find<CCharString*, CCharString>(CCharString*, CCharString*, const CCharString&, const random_access_iterator_tag&);
}