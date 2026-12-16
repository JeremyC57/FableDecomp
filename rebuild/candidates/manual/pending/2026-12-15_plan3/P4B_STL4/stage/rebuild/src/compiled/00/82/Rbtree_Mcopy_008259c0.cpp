// _Rb_tree::_M_copy(_Rb_tree_node<unsigned __int64>* x, _Rb_tree_node<unsigned __int64>* p) -- STLport structural copy of a set<unsigned __int64> subtree: clone x under p, recurse down every right child and walk the left spine iteratively
// Leaf: ?_M_copy@?$_Rb_tree@_K_KU?$_Identity@_K@std@@U?$less@_K@2@V?$allocator@_K@2@@std@@AAEPAU?$_Rb_tree_node@_K@2@PAU32@0@Z
// Port (P4B_STL4, PLAN4 rulings R7 / C5-R1: the shared header's emitted spelling is canonical; R7 port class, the callee takes
//   what the ported caller relocates to): the row-local STLport model is replaced by the unmodified stlport/fable_map.h
//   (FABLE_RETAIL_STLP_TREE_MCOPY_BODY, FABLE_RETAIL_STLP_SET); the row keeps its element types. LEAFEQ PASS against HEAD (same bytes and
//   relocations under the respell map).
//   Was ?_M_copy@?$_Rb_tree@_K_KU?$less@_K@std@@@std@@AAEPAU?$_Rb_tree_node@_K@2@PAU32@0@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x008259C0, 184 bytes (+int3 pad), thiscall `ret 8`; recursive (0x00825A0C / 0x00825A5D).
// Callees: malloc @ 0x00BFEA0E (the node allocator: 0x18-byte nodes), itself.
// Caller: the set<unsigned __int64> copy constructor 0x00826000 (CScriptedMapBrush::ThingsToDelete / ThingsToAdd, the
//   landed CScriptedMapBrush copy ctor 0x00827040 cites it).
// Label: the catalog's "Linked_CloneNode" is descriptive; the body is STLport `_Rb_tree::_M_copy` (the PDB names the
//   members set<unsigned __int64> ThingsToDelete / ThingsToAdd).
// Layout: STLport _Rb_tree_node_base {bool _M_color +0; _M_parent +4; _M_left +8; _M_right +0xC}, the value at +0x10;
//   the tree is {header proxy +0, node count +4, compare +8} (12 bytes).
// Shape: STLport 4.x verbatim: `top = _M_clone_node(x); top->_M_parent = p; if (x->_M_right) top->_M_right =
//   _M_copy(_S_right(x), top); p = top; x = _S_left(x); while (x != 0) { y = _M_clone_node(x); p->_M_left = y;
//   y->_M_parent = p; if (x->_M_right) y->_M_right = _M_copy(_S_right(x), y); p = y; x = _S_left(x); } return top;`
//   with both clones inline (`_M_create_node`: malloc + the null-tested placement copy of the 8-byte key), `this` homed
//   in the frame word for the recursive calls.
#define FABLE_RETAIL_STLP_TREE_MCOPY_BODY
#define FABLE_RETAIL_STLP_SET
#include "stlport/fable_map.h"
namespace std {
template _Rb_tree_node<unsigned __int64>* _Rb_tree<unsigned __int64, unsigned __int64, _Identity<unsigned __int64>, less<unsigned __int64>, allocator<unsigned __int64> >::_M_copy(_Rb_tree_node<unsigned __int64>*, _Rb_tree_node<unsigned __int64>*);
}
