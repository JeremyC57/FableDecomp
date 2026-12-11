// Leaf: ?_M_insert@?$_Rb_tree@KKU?$_Identity@K@std@@U?$less@K@2@V?$allocator@K@2@@std@@AAE?AU?$_Rb_tree_iterator@KU?$_Nonconst_traits@K@std@@@2@PAU_Rb_tree_node_base@2@0ABK0@Z
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "rebuild_abi.h"
#include "stlport/fable_map.h"

namespace std {
typedef _Rb_tree<unsigned long, unsigned long, _Identity<unsigned long>, less<unsigned long>, allocator<unsigned long> > IndexTree;
template IndexTree::iterator IndexTree::_M_insert(_Rb_tree_node_base*, _Rb_tree_node_base*, const unsigned long&, _Rb_tree_node_base*);
}
