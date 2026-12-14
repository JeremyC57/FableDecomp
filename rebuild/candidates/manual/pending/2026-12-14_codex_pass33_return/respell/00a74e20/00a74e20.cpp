// Leaf: ??$fill@PAV?$CArray@VC2DLineF@@@@V1@@std@@YIXPAV?$CArray@VC2DLineF@@@@0ABV1@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#include "engine/C2DLineF.h"
#include "engine/CArray.h"

template void std::fill(CArray<C2DLineF>*, CArray<C2DLineF>*, const CArray<C2DLineF>&);
