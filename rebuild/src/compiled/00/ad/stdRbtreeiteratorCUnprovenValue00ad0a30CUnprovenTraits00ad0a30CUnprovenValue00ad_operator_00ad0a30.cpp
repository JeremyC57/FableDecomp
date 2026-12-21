// std::_Rb_tree_iterator<unsigned long, _Const_traits<unsigned long> >::operator++() -- STLport 4.6 _tree.h: step to the in-order
//   successor (_Rb_global::_M_increment expanded), return *this
// Leaf: ??E?$_Rb_tree_iterator@KU?$_Const_traits@K@std@@@std@@QAEAAU01@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AD0A30, 62 bytes, thiscall.
// Identity: STLport 4.6 _Rb_tree_iterator::operator++ (set<unsigned long>::const_iterator), spelt as its binder
//   QuadricOptimiserInternals::COptimisedPrimitive::PerformSubContraction 0x00ACCBF0 binds it (reloc_bindings) and emits it as a pick-any
//   COMDAT of its own. In no PDB name set (DESCRIPTIVE, one-source:caller-binding).
// Shape: the shared stlport/fable_map.h tree under the binder's STLport opt-ins (FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
//   ...), explicitly instantiated (the member only): this row's pick-any home, comdat_cmp IDENTICAL to the binder's copies (2 / 2 shared).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_POSTINC
#include <new>
#include "stlport/fable_map.h"
typedef std::_Rb_tree_iterator<unsigned long, std::_Const_traits<unsigned long> > TSetULongConstIter;
template TSetULongConstIter& TSetULongConstIter::operator++();
