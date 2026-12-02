// QuadricOptimiserInternals::COptimisedPrimitive::DetectFoldOver(const CVertexPairContraction&) -- true as soon as any sub-contraction of the vertex-pair contraction would fold a face over when its vertices move to the resulting position
// Leaf: ?DetectFoldOver@COptimisedPrimitive@QuadricOptimiserInternals@@AAE_NABVCVertexPairContraction@2@@Z
// Tried: CArray operator[], `m_pData + i`, a signed `long` Size() -- all give the same colouring.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ACD900, length 83 bytes.
// Callees: QuadricOptimiserInternals::COptimisedPrimitive::DetectFoldOver(const CSubContraction&, const C3DVector&) @ 0x00ACD0E0
//   (the private per-pair overload).
// Layout: Ego_r.pdb QuadricOptimiserInternals::CVertexPairContraction (Exists +0, Unsplit +1, CArray<CSubContraction> SubContractions +4,
// Weight2, Cost, C3DVector ResultingPosition, ListIterator) with the retail 12-byte CArray: ResultingPosition at +0x18 (`lea ebx,[esi+18h]`).
// CSubContraction is two vertex indices (8 bytes, `sar 3`, `[eax+edi*8]`).
// Shape: /O2 loop (aligned head), the invariant position address hoisted, the element address and
// the unsigned element count re-derived from the array every iteration; the shared returns put
// `xor al,al` (loop exhausted) before `mov al,1` (found).
// Naming (wfr3 C18, 2026-12-02): the row-local COptimisedPrimitive / CVertexPairContraction / CArray / C3DVector models replaced by
//   engine/COptimisedPrimitive.h (FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_METHODS + _DETECTFOLDOVER_SUB) and engine/QuadricOptimiserTypes.h
//   (FABLE_RETAIL_QUADRIC_CVERTEXPAIRCONTRACTION): the self is the Ego_r.pdb
//   ?DetectFoldOver@COptimisedPrimitive@QuadricOptimiserInternals@@AAE_NABVCVertexPairContraction@2@@Z (was the global pointer form) and the
//   call binds the PDB ?DetectFoldOver@COptimisedPrimitive@QuadricOptimiserInternals@@AAE_NABVCSubContraction@2@ABVC3DVector@@@Z.
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_METHODS
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_DETECTFOLDOVER_SUB
#define FABLE_RETAIL_QUADRIC_CVERTEXPAIRCONTRACTION
#define FABLE_RETAIL_CARRAY_DEBUGGER_BOUNDS_PASS27
#include "engine/C3DVector.h"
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
