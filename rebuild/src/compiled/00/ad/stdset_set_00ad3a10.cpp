// std::set::set(const set& x) -- (set<unsigned long>) STLport copy constructor with the _Rb_tree copy inline: zero the header proxy, malloc the 0x14-byte header node, then either the empty initialisation (root 0, leftmost = rightmost = header) or the out-of-line _M_copy of x's root with leftmost / rightmost found by walking it; copy the node count
// Leaf: ??0?$set@KU?$less@K@std@@V?$allocator@K@2@@std@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AD3A10, 161 bytes (+ int3 padding), thiscall, `ret 4`, returns this.
// Identity: set<unsigned long> -- proven; evidence: the landed QuadricOptimiserInternals code (CIndexList copy 0x00AD62B0, CUniqueVertex 0x00AD4C40, COptimisedVertex::operator= 0x00AD7050) copies Ego_r.pdb CIndexList::Indices (set<unsigned long>) with it; its _M_copy 0x00AD3230 is the landed _Rb_tree<unsigned long, ...>::_M_copy; FableWin.pdb names ??0?$set@KU?$less@K@std@@V?$allocator@K@2@@std@@QAE@ABV01@@Z.
// Label: the manifest's "TreeNode_CopyConstructor" is propagated across byte-identical bodies (the eight rows differ only in the header
//   node size and the _M_copy call); FableWin.pdb names the set copy constructors (and no _Rb_tree copy constructor),
//   so the tree copy is inline in this one.
// Callees: malloc @ 0x00BFEA0E (_Rb_tree_base: allocate(1) of the header node), _Rb_tree::_M_copy(_Link_type x, _Link_type p)
//   @ 0x00AD3230 (thiscall, `ret 8`).
// Body: STLport 4.6 `set(const set& x) : _M_t(x._M_t) {}` with `_Rb_tree(const _Rb_tree& x) :
//   _Rb_tree_base(x.get_allocator()), _M_node_count(0), _M_key_compare(x._M_key_compare) { if (x._M_root() == 0)
//   _M_empty_initialize(); else { _S_color(header) = red; _M_root() = _M_copy(x._M_root(), header); _M_leftmost() =
//   _S_minimum(_M_root()); _M_rightmost() = _S_maximum(_M_root()); } _M_node_count = x._M_node_count; }` -- the red
//   colour store of both branches is hoisted above the test. VC7.1 keeps the tree copy constructor out of line under
//   plain `inline` (a 19-byte forwarder, graded), so stlport/fable_map.h forces it (FABLE_RETAIL_STLP_TREE_COPY_CTOR_BODY).
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_TREE_COPY_CTOR_BODY
#define FABLE_RETAIL_STLP_SET_COPY                                       // the declaration; its one body is below
#include "stlport/fable_map.h"

namespace std {
template <class K, class Compare, class A> set<K, Compare, A>::set(const set<K, Compare, A>& x) : _M_t(x._M_t) { }   // STLport 4.6 _set.h
}
template std::set<unsigned long>::set(const std::set<unsigned long>&);
