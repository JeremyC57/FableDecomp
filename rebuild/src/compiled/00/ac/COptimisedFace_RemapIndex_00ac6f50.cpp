// QuadricOptimiserInternals::COptimisedFace::RemapIndex(unsigned long from, unsigned long to) -- every corner of the triangle that refers to vertex `from` is re-pointed to vertex `to`
// Leaf: ?RemapIndex@COptimisedFace@QuadricOptimiserInternals@@QAEXKK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AC6F50, length 35 bytes, `ret 8`. No callees.
// Name: Ego_r.pdb 0x00C5F810 + FableWin.pdb 0x034C2730 ?RemapIndex@COptimisedFace@QuadricOptimiserInternals@@QAEXKK@Z (was the
//   global-namespace local model ?RemapIndex@COptimisedFace@@QAEXJJ@Z; account B's acctB_b12ab8 request, NFB10 run quad).
// Only caller: COptimisedPrimitive::PerformSubContraction 0x00ACCBF0 (call at 0x00ACCCAB).
// Shape: each of the three vertex indices (+0, +4, +8; Ego_r.pdb COptimisedFace::VertexIndices) is compared with `from` and
//   overwritten with `to` independently.
// Model: the shared engine/QuadricOptimiserTypes.h COptimisedFace (FABLE_RETAIL_QUADRIC_COPTIMISEDFACE) with B's declaration opt-in
//   FABLE_RETAIL_QUADRIC_PERFORMSUBCONTRACTION.
#define FABLE_RETAIL_QUADRIC_COPTIMISEDFACE
#define FABLE_RETAIL_QUADRIC_PERFORMSUBCONTRACTION
#include "engine/QuadricOptimiserTypes.h"

namespace QuadricOptimiserInternals {

void COptimisedFace::RemapIndex(unsigned long from, unsigned long to)
{
    if (VertexIndices[0] == from) VertexIndices[0] = to;
    if (VertexIndices[1] == from) VertexIndices[1] = to;
    if (VertexIndices[2] == from) VertexIndices[2] = to;
}

}
