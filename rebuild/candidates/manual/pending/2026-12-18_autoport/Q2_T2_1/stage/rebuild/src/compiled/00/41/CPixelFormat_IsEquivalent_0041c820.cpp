// std::_Rb_tree_base_iterator::operator==(const _Rb_tree_base_iterator&) const -- two tree iterators are equal when they hold the same node
// Leaf: ??8_Rb_tree_base_iterator@std@@QBE_NABU01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041C820, thiscall `ret 4`: `return _M_node == y._M_node;` via the sub/neg/sbb/inc idiom.
// Identity: STLport 4.6 _tree.h `bool operator==(const _Rb_tree_base_iterator& __y) const { return _M_node == __y._M_node; }`, a
//   member of the non-template _Rb_tree_base_iterator (no template argument to choose). reloc_bindings binds
//   ??8_Rb_tree_base_iterator@std@@QBE_NABU01@@Z -> 0x0041C820 from the landed caller 0x00CBFB7D, and stlport/fable_map.h names
//   0x0041C820 as that comparison (PASS33 note). The landed `CP::IsEquivalent` (catalog "CPixelFormat::IsEquivalent") was a placeholder.
// Shape: the shared stlport/fable_map.h defines the comparison inline; this row emits that one body as a pick-any COMDAT through the
//   0x0041C780 scaffolding (one out-of-line use with inline expansion off), so no object defines a nodup copy.
#include "stlport/fable_map.h"

namespace {
// Fidelity: scaffolding, not retail: the smallest out-of-line use of the header's inline _Rb_tree_base_iterator::operator==, with
// inline expansion switched off for this one helper, so this object emits it as a pick-any COMDAT. Internal to this TU; nothing calls it.
#pragma inline_depth(0)
bool ReferenceRbTreeBaseIteratorEqual(const std::_Rb_tree_base_iterator& x, const std::_Rb_tree_base_iterator& y)
{
    return x == y;
}
#pragma inline_depth()
}
