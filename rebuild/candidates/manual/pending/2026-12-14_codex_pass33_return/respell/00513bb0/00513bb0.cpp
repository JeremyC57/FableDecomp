// Leaf: ??$__uninitialized_copy@PBVC2DLineF@@PAV1@@std@@YIPAVC2DLineF@@PBV1@0PAV1@ABU__false_type@0@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_UNINIT_OUTOFLINE
#include "engine/C2DLineF.h"
#include "engine/CArray.h"

typedef CArray<C2DLineF> Lines;
template C2DLineF* std::__uninitialized_copy(const C2DLineF*, const C2DLineF*, C2DLineF*, const std::__false_type&);
