// Leaf: ??$__copy@PAV?$CCountedPointer@VCSubdivisionTriangle@NShape@@@@PAV1@H@std@@YIPAV?$CCountedPointer@VCSubdivisionTriangle@NShape@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
namespace NShape { class CSubdivisionTriangle; }
typedef CCountedPointer<NShape::CSubdivisionTriangle> CTrianglePtr;
template CTrianglePtr* __fastcall std::__copy<CTrianglePtr*, CTrianglePtr*, int>(CTrianglePtr*, CTrianglePtr*, CTrianglePtr*, const std::random_access_iterator_tag&, int*);
