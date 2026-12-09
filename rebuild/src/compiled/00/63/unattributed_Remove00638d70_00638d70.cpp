// std::_Rb_tree<long, long, _Identity<long>, less<long>, allocator<long> >::erase(iterator position) -- STLport 4.6 _tree.h erase of one node of a set<long>: unlink and rebalance, free the node, drop the count
// Leaf: ?erase@?$_Rb_tree@JJU?$_Identity@J@std@@U?$less@J@2@V?$allocator@J@2@@std@@QAEXU?$_Rb_tree_iterator@JU?$_Nonconst_traits@J@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00638D70, 50 bytes, `ret 4`.
// Identity (DEF64, PRIORITY nfb21 / D-NFB17-2): was the made-up ?Remove_00638d70@CRemovalTable_00638d70@@QAEXPAX@Z over a "removal table".
//   The body is STLport 4.6 _tree.h `erase(iterator)`: _Rb_global<bool>::_Rebalance_for_erase 0x0042A34E on the header's parent / left / right
//   (+4 / +8 / +0xC), the node freed when non-null (free 0x00BFEA14), `--_M_node_count` (+4). Its landed caller 0x0065A7A9
//   (CTCVillage::RemoveTimedoutCrimes) erases from PlayersCrimes, the village's set<long> (Ego_r.pdb CTCVillage), whose tree's range erase
//   0x00638EE0 and insert_unique 0x00512DA0 carry the same _Rb_tree<long,long,_Identity<long>,...> spelling. Descriptive-by-library: no PDB
//   holds STLport instances; the spelling is what VC7.1 emits for STLport 4.6 over the element type the caller proves.
// On stlport/fable_map.h with the 0x00756420 opt-in pair (erase(iterator) body visible); explicit instantiation of the one member.
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#include "stlport/fable_map.h"
template void std::_Rb_tree<long, long, std::_Identity<long>, std::less<long>, std::allocator<long> >::erase(iterator);
