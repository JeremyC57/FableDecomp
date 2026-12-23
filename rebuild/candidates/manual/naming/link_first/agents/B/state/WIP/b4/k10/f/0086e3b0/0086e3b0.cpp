// std::vector<TElement>::_M_insert_overflow -- STLport 4.6: grow to size + max(size, n), copy both halves and construct the new elements between them
// Leaf: ?_M_insert_overflow@?$vector@VCBodyPartMesh@CRandomAppearanceMorph@@V?$allocator@VCBodyPartMesh@CRandomAppearanceMorph@@@std@@@std@@IAEXPAVCBodyPartMesh@CRandomAppearanceMorph@@ABV34@ABU__false_type@2@I_N@Z
// Flags: /O2 /Oy /Gr
// Layout: element stride24 derived from retail pointer division and allocation; concrete identity uncertain except cited caller.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "stlport/fable_containers.h"
#include "engine/CRandomAppearanceMorph.h"
typedef CRandomAppearanceMorph::CBodyPartMesh TElement;
template void std::vector<TElement>::_M_insert_overflow(TElement*, const TElement&, const std::__false_type&, unsigned int, bool);