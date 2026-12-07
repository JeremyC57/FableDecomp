// std::_Rb_tree<unsigned long, pair<const unsigned long, long>, _Select1st<..>, less<unsigned long>, allocator<..> >::_Rb_tree(const less&,
//   const allocator&) -- STLport 4.6 _tree.h constructor: the base (header node) out of line, node count 0, then _M_empty_initialize
// Leaf: ??0?$_Rb_tree@KU?$pair@$$CBKJ@std@@U?$_Select1st@U?$pair@$$CBKJ@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKJ@std@@@2@@std@@QAE@ABU?$less@K@1@ABV?$allocator@U?$pair@$$CBKJ@std@@@1@@Z
// Respell (agent DEF47, 2026-12-07, the 0x004533C5 / 0x005CD2A6 chain): was the made-up ?ListNode_Init_H@ListNodeOwner_004518b7@@QAEPAU1@KK@Z.
//   Its only retail caller is map<unsigned long, long>::map() 0x004533C5 (template structure: the map members of CTCInventoryStats +0x134 and
//   CSpecialEffectsStringMap are map<unsigned long, long> in Ego_r.pdb). The base constructor it calls is 0x0045106F (this run).
// Retail: Fable.exe (TLC, VC7.1) @ 0x004518B7, 42 bytes, `ret 8` (size-optimised TU).
#pragma optimize("s", on)
#include "stlport/fable_map.h"
namespace std {
template _Rb_tree<unsigned long, pair<unsigned long const, long>, _Select1st<pair<unsigned long const, long> >, less<unsigned long>,
    allocator<pair<unsigned long const, long> > >::_Rb_tree(const less<unsigned long>&, const allocator<pair<unsigned long const, long> >&);
} // namespace std
