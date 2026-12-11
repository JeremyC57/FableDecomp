// Leaf: ?_S_maximum@_Rb_tree_node_base@std@@SAPAU12@PAU12@@Z
#define FABLE_RETAIL_STLP_TREE_COPY_CTOR_SMINMAX
#define FABLE_RETAIL_STLP_TREE_NODES_ONLY_PASS32
#include "stlport/fable_map.h"
namespace std {
_Rb_tree_node_base* __cdecl _Rb_tree_node_base::_S_maximum(_Rb_tree_node_base* __x)
{
    while (__x->_M_right != 0)
        __x = __x->_M_right;
    return __x;
}

}
