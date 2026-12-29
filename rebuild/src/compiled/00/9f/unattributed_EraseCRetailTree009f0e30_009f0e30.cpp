// std::map<CCharString, unsigned long>::erase(iterator position) -- STLport 4.6 erase of one node: unlink and rebalance, destroy the key, free the node, --count
// Leaf: ?erase@?$map@VCCharString@@KU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@K@std@@@3@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@K@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@K@std@@@2@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F0E30, 66 bytes, thiscall, `ret 4` (the iterator by value).
// Identity (best evidence): the twin of the landed map<unsigned long, CCodeSectionManager::CSectionDesc>::erase 0x009F0E80 of the same class;
//   the map-against-tree wrapper level is the twin's. Was the stand-in ?Erase_CRetailTree_009f0e30@CRetailTree_009f0e30@@QAEKPAUSNode@1@@Z.
// Callees: _Rb_global<bool>::_Rebalance_for_erase 0x0042A34E (cdecl), CCharString::~CCharString 0x0099EAE0 (the key at +0x10), free 0x00BFEA14.
// The bodies are stlport/fable_map.h's: map::erase(iterator) = `_M_t.erase(position)` with the tree's erase expanded.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#include "fable_string.h"
#include "stlport/fable_map.h"
template void std::map<CCharString, unsigned long>::erase(std::map<CCharString, unsigned long>::iterator);
