// std::_Rb_tree_node_base::_S_maximum(std::_Rb_tree_node_base* __x) -- STLport red-black tree: rightmost node of a subtree
// Retail 0x0041C800, 26 bytes (`ret`, static __cdecl, one argument). Called by the landed
// _Rb_global<bool>::_Rebalance_for_erase (0x0042A446) and three other tree members (0x0042CECB,
// 0x0053CBF6, a jump stub at 0x0042936B). The catalog label "CMemoryAllocatorVariableSize::
// GetNoAllocatedAreas" is propagated; the body is STLport 4.x verbatim:
//   while (__x->_M_right != 0) __x = __x->_M_right; return __x;
// (node: colour byte +0, parent +4, left +8, right +0xC). The O2 loop head is 16-aligned
// (`jmp ; lea ecx,[ecx]`). Twin of _S_minimum 0x0041C7E0 (walks +8).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00621f70/respell/0041c800 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ?_S_maximum@_Rb_tree_node_base@std@@SAPAU12@PAU12@@Z
#define FABLE_RETAIL_STLP_TREE_NODES_ONLY_PASS32
#define FABLE_RETAIL_STLP_TREE_COPY_CTOR_SMINMAX
#include "stlport/fable_map.h"

namespace std {
inline _Rb_tree_node_base* _Rb_tree_node_base::_S_maximum(_Rb_tree_node_base* n)
{
    while (n->_M_right)
        n = n->_M_right;
    return n;
}
}

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
typedef struct std::_Rb_tree_node_base * (*FunctionPtr)(struct std::_Rb_tree_node_base *);
FunctionPtr AddressOfFunction() { return &std::_Rb_tree_node_base::_S_maximum; }
}
