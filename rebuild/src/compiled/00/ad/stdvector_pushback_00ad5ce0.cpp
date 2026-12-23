// CArray<COptimisedEdge>::push_back(const COptimisedEdge& value) -- Construct in spare capacity or delegate growth.
// Leaf: ?push_back@?$CArray@VCOptimisedEdge@QuadricOptimiserInternals@@@@QAEXABVCOptimisedEdge@QuadricOptimiserInternals@@@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Identity: Own overflow00ad4d10 and caller00ac8c48 in COptimisedPrimitive::JoinAdjacentFaces insert FaceA,FaceB,UniqueVertex1,UniqueVertex2 into Edges at retail+0x28; PDB proves class and namespace.
// Name: Ego_r.pdb / FableWin.pdb; the caller 0x00AC8AE0 binds it. CArray adds nothing to the vector's body.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY              // 0x00AD4D10
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CARRAY_PUSHBACK
#define FABLE_RETAIL_QUADRIC_COPTIMISEDFACE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDEDGE
#include "engine/CArray.h"
#include "engine/QuadricOptimiserTypes.h"
template void CArray<QuadricOptimiserInternals::COptimisedEdge>::push_back(const QuadricOptimiserInternals::COptimisedEdge&);
