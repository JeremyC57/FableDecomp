// std::_Rb_tree<unsigned long, pair<const unsigned long, QuadricOptimiserInternals::CContractionReference>, ...>::find(const unsigned long& k) -- the non-const lookup of COptimisedVertex::PairContractions (STLport 4.6 map<unsigned long, CContractionReference>): lower-bound walk from the root, end() unless the found node's key equals k
// Leaf: ?find@?$_Rb_tree@KU?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@U?$_Select1st@U?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@@2@@2@ABK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AD2580, 71 bytes, thiscall, `ret 8` (hidden iterator result + key reference); unsigned compares.
// Identity (NFB10 run find2580, account B's acctB_b12ab8 SPLIT line): every retail caller passes COptimisedVertex::PairContractions
//   (this+0xA8; Ego_r.pdb map<unsigned long, CContractionReference>) through a non-const path: RemovePairContraction 0x00AC8A30 (Ego_r.pdb
//   0x00C61670 + FableWin.pdb 0x034C0490 ?RemovePairContraction@COptimisedVertex@QuadricOptimiserInternals@@QAEXK@Z: lea esi,[ecx+0A8h];
//   find; erase(iterator) 0x00AD4CA0), its two expansions in PerformSubContraction 0x00ACCBF0 (0x00ACCD57 / 0x00ACCD82) and the non-const
//   map::find wrapper 0x00AD2EE0. Its byte-identical twin 0x00AD25D0 is the const find of the same tree (HasPairContraction 0x00AC7FC0,
//   QBE). FableWin.pdb carries both finds of this tree (0x034CD410 QAE, 0x034CD600 QBE; Dinkumware _Tree spellings); the repo STLport
//   spelling is used (EXTRA_RULES 2026-11-20). Retail has no ICF (GOTCHAS nf380), so the address holds this one function. Was the
//   set<unsigned long> const find, whose identity cited CIndexList::GetIntersection 0x00AC8960; that function ends at 0x00AC8A22 and the
//   call at 0x00AC8A44 belongs to RemovePairContraction 0x00AC8A30. The set<unsigned long> const find is the landed 0x00AD2790 (CIndexList::
//   HasIndex 0x00AC7F90, chunk c677), which keeps that spelling: the respell leaves it one name at one address.
// Model: stlport/fable_map.h's default STLport 4.6 `iterator find(const key_type& __x) { return iterator(_M_find(__x)); }` (_M_find
//   expanded), over the shared Quadric value type; explicit instantiation of the member.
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
template _PairContractionTree::iterator _PairContractionTree::find(const unsigned long&);
}
