// Leaf: ??$__copy@PAV?$CArray@VC2DLineF@@@@PAV1@H@std@@YIPAV?$CArray@VC2DLineF@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "engine/C2DLineF.h"
#include "engine/CArray.h"

typedef CArray<C2DLineF> Lines;
template Lines* __fastcall std::__copy(Lines*, Lines*, Lines*, const std::random_access_iterator_tag&, int*);
