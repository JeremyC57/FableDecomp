// Leaf: ??$__copy_backward@PAV?$CArray@VC2DLineF@@@@PAV1@H@std@@YIPAV?$CArray@VC2DLineF@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#include "engine/C2DLineF.h"
#include "engine/CArray.h"

template CArray<C2DLineF>* std::__copy_backward(CArray<C2DLineF>*, CArray<C2DLineF>*, CArray<C2DLineF>*, const std::random_access_iterator_tag&, int*);
