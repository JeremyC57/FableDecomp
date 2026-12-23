// QuadricOptimiserInternals::COptimisedVertex::Kill() -- retire a vertex that a pair contraction merged away: clear Exists, empty its face list and its pair-contraction map
// Leaf: ?Kill@COptimisedVertex@QuadricOptimiserInternals@@QAEXXZ
// Name (NF197, 2026-11-20): FableWin.pdb 0x034CA5B0 ?Kill@COptimisedVertex@QuadricOptimiserInternals@@QAEXXZ, the class's only
//   argument-less void member in either PDB not placed elsewhere, + the body (the vertex is retired: Exists = false, FaceList and
//   PairContractions emptied; thiscall, plain `ret`) + its only caller, the end of the pair contraction 0x00ACCBF0. Was the
//   descriptive Remove (in neither PDB); no landed row references 0x00AD71B0 (exe scan). Classes: the shared engine/QuadricOptimiserTypes.h.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AD71B0, 0x6A bytes, thiscall, plain `ret`.
// Identity: `this` is a COptimisedVertex (retail 0xB8 layout of the landed ~COptimisedVertex 0x00AD7400): FaceList's
// set<unsigned long> at +0x84 (its node erase 0x004CF810), Exists byte at +0x90, PairContractions
// map<unsigned long, CContractionReference> at +0xA8 (its node erase 0x00AD5240). The only caller is the end of the
// pair contraction 0x00ACCBF0 (after the merged cost is copied to the surviving vertex, the other vertex is retired).
// No Ego_r.pdb method matches (inlined there); FableWin.pdb names it Kill (above).
// Callees: _Rb_tree<unsigned long, ...>::_M_erase(node) @ 0x004CF810 (manifest "LTextTreeWalkThrough::BuildTreeArray"
// is a propagation), _Rb_tree<unsigned long, pair<const unsigned long, CContractionReference>>::_M_erase(node)
// @ 0x00AD5240 (thiscall on the tree, root pushed).
// Shape: `Exists = false;` then two inline STLport clear() calls (`if (_M_node_count != 0) { _M_erase(_M_root());
// _M_leftmost() = header; _M_root() = 0; _M_rightmost() = header; _M_node_count = 0; }`) sharing one zero register
// (ebx) for the flag, the count tests and the stores; the tree's address is formed once (`lea esi`).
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

void COptimisedVertex::Kill()
{
    Exists = false;
    FaceList.Clear();
    PairContractions.clear();
}

}
