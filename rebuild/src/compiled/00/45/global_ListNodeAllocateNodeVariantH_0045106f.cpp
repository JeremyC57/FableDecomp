// std::_Rb_tree_base<pair<const unsigned long, long>, allocator<pair<const unsigned long, long> > >::_Rb_tree_base(const allocator&) --
//   STLport 4.6 _tree.h base constructor: the header proxy built with a null node, then the header node allocated (0x18 bytes, malloc)
// Leaf: ??0?$_Rb_tree_base@U?$pair@$$CBKJ@std@@V?$allocator@U?$pair@$$CBKJ@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@$$CBKJ@std@@@1@@Z
// Respell (agent DEF47, 2026-12-07, the map<unsigned long, long> constructor chain of 0x004533C5 / 0x005CD2A6): was the made-up free function
//   ?ListNode_AllocateNode_Variant_H@@YIPAPAXPAPAXPAX1@Z. Its only retail caller is the tree constructor 0x004518B7 (`push [esp+0Ch]` = the
//   allocator argument, ecx = the tree), which the map<unsigned long, long> default constructor 0x004533C5 calls; the three callers' members
//   are map<unsigned long, long> in Ego_r.pdb (template structure; no PDB carries STLport's _Rb_tree_base).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045106F, 22 bytes, `ret 4` (size-optimised TU): `and [esi],0 ; push 18h ; call malloc 0x00BFEA0E`.
#pragma optimize("s", on)
#include "stlport/fable_map.h"
namespace std {
template _Rb_tree_base<pair<unsigned long const, long>, allocator<pair<unsigned long const, long> > >::_Rb_tree_base(
    const allocator<pair<unsigned long const, long> >&);
} // namespace std
