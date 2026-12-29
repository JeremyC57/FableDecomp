// std::_Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, CIntelligentPointer<CThing> >, ..>::erase(iterator position) -- STLport 4.6 erase of one node: unlink and rebalance, destroy the value, free the node, --count
// Leaf: ?erase@?$_Rb_tree@_KU?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@U?$_Select1st@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@@2@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@U?$_Nonconst_traits@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@@2@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00782F60, 66 bytes, thiscall, `ret 4` (the iterator by value). No code of Fable.exe calls it.
// Identity (code shape and order): with STLport's bodies visible the unit of CTCBoastingCrowdControl::GetCrowd 0x00783A30 (map HeroCrowdThings in Ego_r.pdb) writes both
//   erase functions, the tree's first and then the map's, each with these 66 bytes, and GetCrowd calls the map's. In Fable.exe GetCrowd calls 0x00783CC0 and nothing calls
//   0x00782F60, which stands first: 0x00782F60 is the tree's, 0x00783CC0 the map's. The landed pairs 0x007921C0 / 0x00792640, 0x00797760 / 0x00797A60 and
//   0x00519560 / 0x0051A2F0 stand the same way: the tree's first and not called, the map's behind it and called. Was the stand-in ?Erase_CRetailTree_00782f60@CRetailTree_00782f60@@QAEKPAUSNode@1@@Z.
// Callees: _Rb_global<bool>::_Rebalance_for_erase 0x0042A34E (cdecl), CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10 (the value at +0x18), free 0x00BFEA14.
// The body is stlport/fable_map.h's; the explicit instantiation emits it as its own COMDAT.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_map.h"
class CThing;
template void std::_Rb_tree<unsigned __int64, std::pair<unsigned __int64 const, CIntelligentPointer<CThing> >, std::_Select1st<std::pair<unsigned __int64 const, CIntelligentPointer<CThing> > >, std::less<unsigned __int64>, std::allocator<std::pair<unsigned __int64 const, CIntelligentPointer<CThing> > > >::erase(iterator);
