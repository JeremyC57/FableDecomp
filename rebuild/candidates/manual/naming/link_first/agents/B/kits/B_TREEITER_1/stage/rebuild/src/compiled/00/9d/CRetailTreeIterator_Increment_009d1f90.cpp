// std::_Rb_tree_iterator::operator++() -- STLport 4.6 tree iterator pre-increment (_Rb_global::_M_increment inlined), value type pair<const CCharString, vector<unsigned long> >
// Leaf: ??E?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@V?$vector@KV?$allocator@K@std@@@std@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@V?$vector@KV?$allocator@K@std@@@std@@@std@@@2@@std@@QAEAAU01@XZ
// Identity: called from 0x009D4380, the hinted insert_unique of this map, which also calls 0x009D23A0 (this map's operator--, bound by 0x009D41B0 agree_std); the caller's object emits this exact spelling as its own pick-any copy of the iterator step it calls.
//   Retail has no identical-code folding, so each byte-identical body is one instantiation (one value type). The body is STLport 4.6
//   _Rb_tree_iterator::operator++ (the 0x0056CD10 / 0x004AA220 form). Was the invented stand-in CRetailTreeIterator::Increment (group-1 collision: one
//   spelling defined strongly at 7 addresses).
// Model: stlport/fable_map.h + the explicit instantiation of the member (its own COMDAT, as retail). The size-body opt-in makes the
//   _Rb_global<bool> pick-any copy the TU also emits the owner's (row 0x004292C0) body.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
template std::_Rb_tree_iterator<std::pair<const CCharString, std::vector<unsigned long> >, std::_Nonconst_traits<std::pair<const CCharString, std::vector<unsigned long> > > >& std::_Rb_tree_iterator<std::pair<const CCharString, std::vector<unsigned long> >, std::_Nonconst_traits<std::pair<const CCharString, std::vector<unsigned long> > > >::operator++();
