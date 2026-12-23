// Leaf: ?_M_insert_overflow@?$vector@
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
