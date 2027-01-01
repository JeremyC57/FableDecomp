// std::map::map(const map& x) -- (map<unsigned long, long>) STLport copy constructor with the _Rb_tree copy inline: zero the header proxy, malloc the 0x18-byte header node, then either the empty initialisation (root 0, leftmost = rightmost = header) or the out-of-line _M_copy of x's root with leftmost / rightmost found by walking it; copy the node count
// Leaf: ??0?$map@KJU?$less@K@std@@V?$allocator@U?$pair@$$CBKJ@std@@@2@@std@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A96E40, 161 bytes (+ int3 padding), thiscall, `ret 4`, returns this.
// Identity: map<unsigned long, long> -- proven; evidence: the landed CVertexGroupBlock copies (list push_back 0x00ADCE10, range insert 0x00ADCC80, uninitialized fill 0x00ADC3B0) copy Ego_r.pdb CVertexGroupBlock::GroupToIndexMap (map<unsigned long, long>) with it; 0x18-byte nodes; FableWin.pdb names ??0?$map@KJU?$less@K@std@@...@QAE@ABV01@@Z.
// Label: the manifest's "std::list_Copy" is propagated across byte-identical bodies (the eight rows differ only in the header
//   node size and the _M_copy call); FableWin.pdb names the map copy constructors (and no _Rb_tree copy constructor),
//   so the tree copy is inline in this one.
// Callees: malloc @ 0x00BFEA0E (_Rb_tree_base: allocate(1) of the header node), _Rb_tree::_M_copy(_Link_type x, _Link_type p)
//   @ 0x0045C811 (thiscall, `ret 8`).
// Body: STLport 4.6 `map(const map& x) : _M_t(x._M_t) {}` with `_Rb_tree(const _Rb_tree& x) :
//   _Rb_tree_base(x.get_allocator()), _M_node_count(0), _M_key_compare(x._M_key_compare) { if (x._M_root() == 0)
//   _M_empty_initialize(); else { _S_color(header) = red; _M_root() = _M_copy(x._M_root(), header); _M_leftmost() =
//   _S_minimum(_M_root()); _M_rightmost() = _S_maximum(_M_root()); } _M_node_count = x._M_node_count; }` -- the red
//   colour store of both branches is hoisted above the test. VC7.1 keeps the tree copy constructor out of line under
//   plain `inline` (a 19-byte forwarder, graded); stlport/fable_map.h forces it (FABLE_RETAIL_STLP_TREE_COPY_CTOR_BODY).
// Pick-any copies: map<unsigned long, long>'s other tree members are size code in Fable.exe (0x0045106F, 0x004507A1, 0x00451046, 0x004518E1);
//   FABLE_RETAIL_STLP_TREE_ULONG_LONG_SIZE_OWNER with _CTORS_SIZE_ONE compiles this object's copies of them so.
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_TREE_ULONG_LONG_SIZE_OWNER
#define FABLE_RETAIL_STLP_TREE_ULONG_LONG_CTORS_SIZE_ONE
#define FABLE_RETAIL_STLP_TREE_COPY_CTOR_BODY
#define FABLE_RETAIL_STLP_MAP_COPY_CTOR_BODY
#include "stlport/fable_map.h"

template std::map<unsigned long, long>::map(const std::map<unsigned long, long>&);
