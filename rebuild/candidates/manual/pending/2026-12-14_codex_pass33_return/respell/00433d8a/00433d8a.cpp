// Leaf: ??$__uninitialized_copy@PBVCWideString@@PAV1@@std@@YIPAVCWideString@@PBV1@0PAV1@ABU__false_type@0@@Z
// Flags: /O2 /Oy /W3 /Gr /Os
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#include "fable_string.h"
#include "stlport/fable_containers.h"
template CWideString* std::__uninitialized_copy<const CWideString*, CWideString*>(const CWideString*, const CWideString*, CWideString*, const std::__false_type&);
