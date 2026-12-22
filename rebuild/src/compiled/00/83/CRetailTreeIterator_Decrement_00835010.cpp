// std set<void*> tree -- STLport 4.6 _tree.h iterator pre-decrement (_Rb_global::_M_decrement expanded)
// Leaf: ??F?$_Rb_tree_iterator@PAXU?$_Nonconst_traits@PAX@std@@@std@@QAEAAU01@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00835010, 79 bytes.
// Identity: only caller insert_unique 00835560; Ego_r layout CThingAICreature.Suspenders = set<void*>
// Model: the shared stlport/fable_map.h and the element type's shared header; the explicit instantiation emits the member as its own COMDAT.
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
template std::_Rb_tree_iterator<void*, std::_Nonconst_traits<void*> >& std::_Rb_tree_iterator<void*, std::_Nonconst_traits<void*> >::operator--();
