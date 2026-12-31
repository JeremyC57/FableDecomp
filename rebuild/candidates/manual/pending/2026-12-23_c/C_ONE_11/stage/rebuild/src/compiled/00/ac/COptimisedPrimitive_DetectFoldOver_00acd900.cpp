// Leaf: ?DetectFoldOver@COptimisedPrimitive@QuadricOptimiserInternals@@AAE_NABVCVertexPairContraction@2@@Z
// COptimisedPrimitive::DetectFoldOver(CVertexPairContraction*) -- true as soon as any sub-contraction of the vertex-pair contraction would fold a face over when its vertices move to the resulting position
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ACD900, length 83 bytes.
// Callees: COptimisedPrimitive::DetectFoldOver(CSubContraction*, C3DVector*) @ 0x00ACD0E0 (the per-pair test; manifest-typed).
// Layout: Ego_r.pdb QuadricOptimiserInternals::CVertexPairContraction (Exists +0, Unsplit +1,
// CArray<CSubContraction> SubContractions +4, Weight2, Cost, C3DVector ResultingPosition +0x1c,
// ListIterator) with the retail 12-byte CArray: ResultingPosition at +0x18 (`lea ebx,[esi+18h]`).
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CQUADRIC_MEMBERS
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#define FABLE_RETAIL_QUADRIC_COPTIMISEDVERTEX_GROUPS
#define FABLE_RETAIL_QUADRIC_COPTIMISEDFACE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDEDGE
#define FABLE_RETAIL_QUADRIC_CVERTEXPAIRCONTRACTION
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_METHODS
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_DETECTFOLDOVER_SUB
#include "engine/QuadricOptimiserTypes.h"
#include "engine/COptimisedPrimitive.h"
namespace QuadricOptimiserInternals {
bool COptimisedPrimitive::DetectFoldOver(const CVertexPairContraction& contraction)
{
    for (unsigned long i = 0; i < contraction.SubContractions.size(); ++i) {
        if (DetectFoldOver(contraction.SubContractions[i], contraction.ResultingPosition))
            return true;
    }
    return false;
}
}
