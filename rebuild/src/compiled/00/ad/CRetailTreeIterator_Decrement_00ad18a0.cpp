// std::_Rb_tree_iterator::operator--() -- STLport 4.6 tree iterator pre-decrement (_Rb_global::_M_decrement inlined), value type pair<const pair<long, long>, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> >
// Leaf: ??F?$_Rb_tree_iterator@U?$pair@$$CBU?$pair@JJ@std@@V?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@@std@@U?$_Nonconst_traits@U?$pair@$$CBU?$pair@JJ@std@@V?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@@std@@@2@@std@@QAEAAU01@XZ
// Identity: called from 0x00AD4720 (std::_Rb_tree::insert_unique of this map, agree_std) and 0x00AD5630; the caller's object emits this exact spelling as its own pick-any copy of the iterator step it calls (Ego_r.pdb type map<pair<long,long>, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> >).
//   Retail has no identical-code folding, so each byte-identical body is one instantiation (one value type). The body is STLport 4.6
//   _Rb_tree_iterator::operator-- (the 0x0056CD10 / 0x004AA220 form). Was the invented stand-in CRetailTreeIterator::Decrement (group-1 collision: one
//   spelling defined strongly at 8 addresses).
// Model: stlport/fable_map.h + the explicit instantiation of the member (its own COMDAT, as retail). The size-body opt-in makes the
//   _Rb_global<bool> pick-any copy the TU also emits the owner's (row 0x004294E2) body.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#include "engine/CCountedPointer.h"
namespace QuadricOptimiserInternals { class CVertexPairContraction; }
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
template std::_Rb_tree_iterator<std::pair<const std::pair<long, long>, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> >, std::_Nonconst_traits<std::pair<const std::pair<long, long>, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> > > >& std::_Rb_tree_iterator<std::pair<const std::pair<long, long>, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> >, std::_Nonconst_traits<std::pair<const std::pair<long, long>, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> > > >::operator--();
