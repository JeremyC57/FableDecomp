// std::_Rb_tree::_M_find(const key_type& k) const -- (map<NUISystem::CComponent*, pair<CWideString, long> > (CTCInventoryTrade::NumBuyableThings / NumSellableThings)) STLport exact-key lookup over an unsigned 32-bit key: walk from the root keeping the last node whose key is not less than k, then return it unless it is the header or k is less than its key (then the header, i.e. end())
// Leaf: ??$_M_find@PAVCComponent@NUISystem@@@?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@4@@std@@ABEPAU?$_Rb_tree_node@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@1@ABQAVCComponent@NUISystem@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005B1A8D, 54 bytes (unaligned entry, size-optimised TU), thiscall, `ret 4`;
//   returns the node pointer (header node pointer = end()).
// Identity (proven): map<NUISystem::CComponent*, pair<CWideString, long> > (CTCInventoryTrade::NumBuyableThings / NumSellableThings); evidence: CTCInventoryTrade::FinalConstructSubtitles / FinalRefreshSubtitles(PC) / ConstructNormalShopList / RefreshBuyPossibilityNumbers(PC) / ConstructActual*InventoryPC / BuyItem call it on this+0x1B0 / +0x1BC: NumBuyableThings / NumSellableThings (Ego_r.pdb map<NUISystem::CComponent*, pair<CWideString, long> > at +492 / +508; the retail chain of 12-byte maps from SellListsByCategory 0x180).
// Node layout: color +0, parent +4, left +8, right +0xC, key at +0x10 (first word of the value); tree: header node
//   pointer +0, node count +4, comparator +8. Only the key is read; the mapped type only names the instantiation.

// Name: by form (STLport 4.6 member template _M_find<Key>; its landed callers bind this spelling); no PDB name set has it.
// Shape: the shared STLport 4.6 body (stlport/fable_map.h, stlport/fable_containers.h), explicitly instantiated on the real types; size TU.
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"
namespace NUISystem { class CComponent; }
#pragma optimize("s", on)
template std::_Rb_tree_node<std::pair<NUISystem::CComponent* const, std::pair<CWideString, long> > >* std::_Rb_tree<NUISystem::CComponent*, std::pair<NUISystem::CComponent* const, std::pair<CWideString, long> >, std::_Select1st<std::pair<NUISystem::CComponent* const, std::pair<CWideString, long> > >, std::less<NUISystem::CComponent*>, std::allocator<std::pair<NUISystem::CComponent* const, std::pair<CWideString, long> > > >::_M_find<NUISystem::CComponent*>(NUISystem::CComponent* const&) const;
