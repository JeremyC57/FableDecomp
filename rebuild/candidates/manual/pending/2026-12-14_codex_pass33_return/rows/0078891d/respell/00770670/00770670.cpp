// Leaf: ??$__destroy_aux@PAV?$vector@U?$pair@VC3DVector@@V1@@std@@V?$allocator@U?$pair@VC3DVector@@V1@@std@@@2@@std@@@std@@YIXPAV?$vector@U?$pair@VC3DVector@@V1@@std@@V?$allocator@U?$pair@VC3DVector@@V1@@std@@@2@@0@0ABU__false_type@0@@Z
// Descriptive: one-source:caller. The original 35-byte nested-vector destructor forwards its two bounds to this 43-byte STLport destruction specialization. A second 43-byte copy appears in the corrected 00770950 object.
// Flags: /Gr
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
typedef std::pair<C3DVector, C3DVector> PointPair;
typedef std::vector<PointPair> Trail;
typedef std::vector<Trail> TrailLists;

template void FABLE_FASTCALL std::__destroy_aux(Trail*, Trail*, const std::__false_type&);
