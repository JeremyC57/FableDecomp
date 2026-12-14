// Leaf: ??$__uninitialized_copy@PAV?$CArray@VC2DLineF@@@@PAV1@@std@@YIPAV?$CArray@VC2DLineF@@@@PAV1@00ABU__false_type@0@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_UNINIT_OUTOFLINE
#include "engine/C2DLineF.h"
#include "engine/CArray.h"

typedef CArray<C2DLineF> Lines;
template Lines* std::__uninitialized_copy(Lines*, Lines*, Lines*, const std::__false_type&);
