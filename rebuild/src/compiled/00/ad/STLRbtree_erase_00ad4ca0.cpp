// std::_Rb_tree<unsigned long, pair<const unsigned long, QuadricOptimiserInternals::CContractionReference>, ...>::erase(iterator position) -- unlink one node of COptimisedVertex::PairContractions, destroy its CContractionReference (release the counted pointer), free the node, drop the count
// Leaf: ?erase@?$_Rb_tree@KU?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@U?$_Select1st@U?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@@2@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@@2@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AD4CA0, 0x67 bytes (+ int3 padding), thiscall, `ret 4` (the iterator by value).
// Identity (NFB10 run quad): retail callers are COptimisedVertex::RemovePairContraction 0x00AC8A30 (0x00AC8A54; Ego_r.pdb 0x00C61670 +
//   FableWin.pdb 0x034C0490, `lea esi,[ecx+0A8h]` = PairContractions, Ego_r.pdb map<unsigned long, CContractionReference>), its two
//   expansions in PerformSubContraction 0x00ACCBF0 (0x00ACCD67 / 0x00ACCD92) and the map::erase(iterator) wrapper 0x00AD5CA0 (0x00AD5CA9).
//   The byte-identical twin 0x00AD3C30 (callers 0x00AC8834 / 0x00AC8A7D / 0x00ACCE6B / 0x00ACDA83 / 0x00AD4B99) is the
//   multimap<float, CCountedPointer<CVertexPairContraction> > erase this row was labelled as. stlport/fable_map.h's
//   FABLE_RETAIL_STLP_TREE_ERASE comment already maps 0x00AD4CA0 to this map. FableWin.pdb carries the erase of this tree
//   (Dinkumware _Tree spellings); the repo STLport spelling is used (EXTRA_RULES 2026-11-20), the one B's 0x00ACCBF0 binds.
//   Was the local-model ?erase@?$_Rb_tree@MV?$pair@$$CBMV?$CCountedPointer@...@@QAEXU?$_Rb_tree_iterator@...@Z.
// Callees: _Rb_global<bool>::_Rebalance_for_erase 0x0042A34E, the count block's DeleteFunc, operator delete 0x00BFE9BC, free 0x00BFEA14.
// Model: stlport/fable_map.h erase(iterator) with its body (FABLE_RETAIL_STLP_TREE_ERASE + _BODY, as landed 0x00756420) over the shared
//   Quadric value type; explicit instantiation of the member.
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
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

namespace std {
typedef pair<const unsigned long, QuadricOptimiserInternals::CContractionReference> _PairContractionValue;
typedef _Rb_tree<unsigned long, _PairContractionValue, _Select1st<_PairContractionValue>, less<unsigned long>, allocator<_PairContractionValue> > _PairContractionTree;
template void _PairContractionTree::erase(_PairContractionTree::iterator);
}
