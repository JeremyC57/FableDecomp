// std::_Rb_tree_base of map<EObjectAugmentationType, CDefString>: _Rb_tree_base(const allocator_type&) -- STLport 4.6 tree base constructor: allocate the 0x18-byte header node
// Leaf: ??0?$_Rb_tree_base@U?$pair@$$CBW4EObjectAugmentationType@@VCDefString@@@std@@V?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@VCDefString@@@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@VCDefString@@@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DB9C8, thiscall, `ret 4`, /Os (`and dword ptr [esi],0 ; push 18h ; call malloc`).
// Type: called by the tree constructor 0x004DD301 of map<EObjectAugmentationType, CDefString>; see 0x004DF8AD. The node is 0x10 bytes plus the value.
// Name: STLport 4.6 _tree.h `_Rb_tree_base(const allocator_type& __a)`.
// Callee: malloc 0x00BFEA0E (allocator<_Rb_tree_node>::allocate, expanded).
// Model: the landed 0x004512B6 form (explicit instantiation of the one member).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "stlport/fable_map.h"
#include "engine/CDefString.h"
#include "engine/EObjectAugmentationType.h"
template std::_Rb_tree_base<std::pair<EObjectAugmentationType const, CDefString>, std::allocator<std::pair<EObjectAugmentationType const, CDefString> > >::_Rb_tree_base(
    const std::allocator<std::pair<EObjectAugmentationType const, CDefString> >&);
