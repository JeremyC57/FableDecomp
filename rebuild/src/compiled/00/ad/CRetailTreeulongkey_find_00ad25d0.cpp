// std::_Rb_tree<unsigned long, pair<const unsigned long, QuadricOptimiserInternals::CContractionReference>, ...>::find(const unsigned long& k) const -- the const lookup of COptimisedVertex::PairContractions (STLport 4.6 map<unsigned long, CContractionReference>): lower-bound walk from the root, end() unless the found node's key equals k
// Leaf: ?find@?$_Rb_tree@KU?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@U?$_Select1st@U?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@@2@@std@@QBE?AU?$_Rb_tree_iterator@U?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@U?$_Const_traits@U?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@@2@@2@ABK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AD25D0, 71 bytes, thiscall, `ret 8` (hidden iterator result + key reference); unsigned compares.
// Identity (NFB10 run quad): retail callers are COptimisedVertex::HasPairContraction 0x00AC7FC0 (QBE, const; Ego_r.pdb 0x00C60AC0 +
//   FableWin.pdb 0x034C0810), which passes this+0xA8 = PairContractions (Ego_r.pdb map<unsigned long, CContractionReference>), and the
//   unlanded const map::find wrapper 0x00AD2F00. Its byte-identical twin 0x00AD2580 is the non-const find of the same tree (called by
//   RemovePairContraction 0x00AC8A30 / 0x00ACCD57 / 0x00ACCD82 and the non-const wrapper 0x00AD2EE0). Both PDB sets carry the const find
//   of this tree (Ego_r 0x004C6B70, FableWin 0x034CD600, Dinkumware _Tree spellings); the repo STLport spelling is used (EXTRA_RULES
//   2026-11-20). Was the made-up ?find@CRetailTree_ulongkey@@QAE?AUiterator@1@ABK@Z.
// Model: stlport/fable_map.h with FABLE_RETAIL_STLP_TREE_CONSTFIND (STLport 4.6 `const_iterator find(const _KT&) const { return
//   const_iterator(_M_find(__k)); }`, _M_find expanded), over the shared Quadric value type; explicit instantiation of the member.
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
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
template _PairContractionTree::const_iterator _PairContractionTree::find(const unsigned long&) const;
}
