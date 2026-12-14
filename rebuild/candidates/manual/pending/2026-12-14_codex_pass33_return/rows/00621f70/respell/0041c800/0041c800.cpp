// Flags: /O2 /Oy /W3
// Leaf: ?_S_maximum@_Rb_tree_node_base@std@@SAPAU12@PAU12@@Z
#define FABLE_RETAIL_STLP_TREE_NODES_ONLY_PASS32
#define FABLE_RETAIL_STLP_TREE_COPY_CTOR_SMINMAX
#include "stlport/fable_map.h"

namespace std {
_Rb_tree_node_base* _Rb_tree_node_base::_S_maximum(_Rb_tree_node_base* n)
{
    while (n->_M_right)
        n = n->_M_right;
    return n;
}
}
