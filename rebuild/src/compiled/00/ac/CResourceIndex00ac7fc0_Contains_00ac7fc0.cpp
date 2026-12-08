// QuadricOptimiserInternals::COptimisedVertex::HasPairContraction(unsigned long index) const -- whether the vertex's PairContractions map holds an entry keyed by `index`
// Leaf: ?HasPairContraction@COptimisedVertex@QuadricOptimiserInternals@@QBE_NK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AC7FC0, length 41 bytes, `ret 4`.
// Name: Ego_r.pdb 0x00C60AC0 + FableWin.pdb 0x034C0810 ?HasPairContraction@COptimisedVertex@QuadricOptimiserInternals@@QBE_NK@Z (was
//   the made-up ?Contains@CResourceIndex_00ac7fc0@@QBE_NK@Z; account B's acctB_b12ab8 request, NFB10 run quad). Callers: only
//   PerformSubContraction 0x00ACCBF0 (0x00ACCC54 / 0x00ACCC64), where FableWin 0x034C9D33 / 0x034C9D46 call HasPairContraction.
// Callee: the const find of the PairContractions tree (Ego_r.pdb COptimisedVertex +0xA8 map<unsigned long, CContractionReference>),
//   out of line 0x00AD25D0 (hidden const_iterator result, the key passed by the address of its argument slot); the result's node is
//   compared with the tree's header (end()), read after the call: the found iterator is a named local (the one-expression form
//   `find(index) != end()` evaluates end() first under VC7.1 and reads the header before the call, 2 bytes longer).
// Model: the shared engine/QuadricOptimiserTypes.h COptimisedVertex with B's FABLE_RETAIL_QUADRIC_PERFORMSUBCONTRACTION opt-in (typed
//   PairContractions + this declaration) over stlport/fable_map.h, whose default const find is declared only (the opaque call).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#define FABLE_RETAIL_QUADRIC_COPTIMISEDVERTEX_GROUPS
#define FABLE_RETAIL_QUADRIC_COPTIMISEDFACE
#define FABLE_RETAIL_QUADRIC_CVERTEXPAIRCONTRACTION
#define FABLE_RETAIL_QUADRIC_PERFORMSUBCONTRACTION
#include <new>
#include "stlport/fable_map.h"
#include "engine/CArray.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/QuadricOptimiserTypes.h"

namespace QuadricOptimiserInternals {

bool COptimisedVertex::HasPairContraction(unsigned long index) const
{
    std::map<unsigned long, CContractionReference>::const_iterator itr = PairContractions.find(index);
    return itr != PairContractions.end();
}

}
