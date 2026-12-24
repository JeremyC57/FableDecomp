// Leaf: ?_M_fill_insert@?$vector@VCBlurredAttitudesDef@@V?$allocator@VCBlurredAttitudesDef@@@std@@@std@@QAEXPAVCBlurredAttitudesDef@@IABV3@@Z
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE        // 0x0067CAD0
#define FABLE_RETAIL_BLURRED_ATTITUDES_PASS29
#define FABLE_RETAIL_CBLURREDATTITUDESDEF_IMPLICIT_CTOR
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_PDCB_IMPLICIT_ASSIGN
#define FABLE_RETAIL_CVECTORMAP_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_PARENTDEF_ORIGINAL_COPY_BODY_PASS33
#define FABLE_RETAIL_CPARENTDEFCLASSBASE_SUBDEF_MAP_COPY_PASS33
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CBlurredAttitudesDef.h"

// Landed in units of their own; resize calls them.
extern template CBlurredAttitudesDef* __fastcall std::__copy_backward(CBlurredAttitudesDef*, CBlurredAttitudesDef*, CBlurredAttitudesDef*, const std::random_access_iterator_tag&, int*);   // 0x0067C8B0
extern template void __fastcall std::fill(CBlurredAttitudesDef*, CBlurredAttitudesDef*, const CBlurredAttitudesDef&);   // 0x0067C720
extern template CBlurredAttitudesDef* __fastcall std::__copy(CBlurredAttitudesDef*, CBlurredAttitudesDef*, CBlurredAttitudesDef*, const std::random_access_iterator_tag&, int*);   // 0x0067C7E0

template void std::vector<CBlurredAttitudesDef>::resize(unsigned int);
template void std::vector<CBlurredAttitudesDef >::_M_insert_overflow(CBlurredAttitudesDef*, const CBlurredAttitudesDef&, const std::__false_type&, unsigned int, bool);
