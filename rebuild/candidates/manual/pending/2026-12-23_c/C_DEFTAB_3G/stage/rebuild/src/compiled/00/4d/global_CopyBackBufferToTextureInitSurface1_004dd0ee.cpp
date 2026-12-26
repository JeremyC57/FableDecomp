// std::_Rb_tree of map<EQuestCardPrerequisite, long>: _Rb_tree(const less&, const allocator_type&) -- STLport 4.6 tree constructor:
//   _Rb_tree_base(alloc) allocates the header, then count 0, header red, no parent, linked to itself
// Leaf: ??0?$_Rb_tree@W4EQuestCardPrerequisite@@U?$pair@$$CBW4EQuestCardPrerequisite@@J@std@@U?$_Select1st@U?$pair@$$CBW4EQuestCardPrerequisite@@J@std@@@3@U?$less@W4EQuestCardPrerequisite@@@3@V?$allocator@U?$pair@$$CBW4EQuestCardPrerequisite@@J@std@@@3@@std@@QAE@ABU?$less@W4EQuestCardPrerequisite@@@1@ABV?$allocator@U?$pair@$$CBW4EQuestCardPrerequisite@@J@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DD0EE, 42 bytes, thiscall, `ret 8`, /Os.
// Type: called by map<EQuestCardPrerequisite, long>::map() 0x004DF7D3; see there.
// Name: STLport 4.6 _tree.h `_Rb_tree(const _Compare& __comp, const allocator_type& __a)`.
// Callee: the base constructor 0x004DB771.
// Model: the landed 0x00451A9C form.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
enum EQuestCardPrerequisite;
template std::_Rb_tree<EQuestCardPrerequisite, std::pair<EQuestCardPrerequisite const, long>, std::_Select1st<std::pair<EQuestCardPrerequisite const, long> >, std::less<EQuestCardPrerequisite>, std::allocator<std::pair<EQuestCardPrerequisite const, long> > >::_Rb_tree(
    const std::less<EQuestCardPrerequisite>&, const std::allocator<std::pair<EQuestCardPrerequisite const, long> >&);
