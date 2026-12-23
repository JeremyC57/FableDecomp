// std::_Rb_tree_base_iterator::operator!=(const std::_Rb_tree_base_iterator&) const -- STLport 4.6: do the two iterators stand on different nodes
// Leaf: ??9_Rb_tree_base_iterator@std@@QBE_NABU01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041C830, 22 bytes, `ret 4`.
// Identity: called out of line by the size-built 0x0041E6D3 for `it != map.end()`; an inline member of stl/_tree.h, kept once.
#include "stlport/fable_map.h"

namespace {
// Fidelity: scaffolding, not retail. Uses the inline member, so that VC7.1 emits it.
bool EmitNotEqual(const std::_Rb_tree_base_iterator& a, const std::_Rb_tree_base_iterator& b) { return a != b; }
}
